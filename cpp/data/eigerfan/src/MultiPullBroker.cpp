#include <iostream>
#include <string>
#include <sstream>

#include <log4cxx/logger.h>  // getLogger

#include "EigerDefinitions.h"
#include "MultiPullBroker.h"

using namespace Eiger;

MultiPullBroker::MultiPullBroker(
  std::string_view sink_endpoint,
  int thread_count
) :
  sink_endpoint_(sink_endpoint),
  messages_received_(0)
{
  logger_ = log4cxx::Logger::getLogger("EigerFan.MultiPullBroker");
  this->worker_threads_.reserve(thread_count);
}

MultiPullBroker::~MultiPullBroker() {
  this->shutdown();
}

/**
 * Spawn worker threads to connect to endpoint
 *
 * \param[in] endpoint Endpoint of socket to pull data from
 * \param[in] inproc_context zmq context to create inproc socket in
 */
void MultiPullBroker::connect(std::string& endpoint, void* inproc_context) {
  // Store inproc context for workers to create sockets in
  this->inproc_context_ = static_cast<zmq::context_t*>(inproc_context);

  LOG4CXX_INFO(logger_, "Spawning " << worker_threads_.capacity() << " worker threads");
  size_t capacity = worker_threads_.capacity();
  for (int _i = 0; _i < capacity; _i++) {
    worker_threads_.push_back(std::jthread(&MultiPullBroker::worker_loop, this, std::ref(endpoint)));
  }
}

/**
 * Entry point for worker threads
 *
 * \param[in] endpoint Endpoint of socket to pull data from
 */
void MultiPullBroker::worker_loop(std::string& endpoint) {

  // Create source in new isolated context
  // It is important to create a new context in each worker thread, as there are
  // throughput limitations to a context shared between threads. Increasing ZMQ IO
  // threads on the context is not sufficient.
  zmq::context_t source_context(1);
  zmq::socket_t source_socket(source_context, ZMQ_PULL);
  source_socket.setsockopt(ZMQ_SNDHWM, &WORKER_HWM, sizeof(WORKER_HWM));
  source_socket.setsockopt(ZMQ_LINGER, &LINGER_TIMEOUT, sizeof(LINGER_TIMEOUT));
  source_socket.connect(endpoint.c_str());

  // Create sink socket in context of main thread
  // The sink sockets must use the context from the main thread to use the inproc://
  // protocol. If it uses a different context the client will not see the messages.
  zmq::socket_t sink_socket(*this->inproc_context_, ZMQ_PUSH);
  sink_socket.setsockopt(ZMQ_SNDHWM, &WORKER_HWM, sizeof(WORKER_HWM));
  sink_socket.setsockopt(ZMQ_LINGER, &LINGER_TIMEOUT, sizeof(LINGER_TIMEOUT));
  sink_socket.connect(this->sink_endpoint_.data());

  // Initialise recv variables
  

  // Run loop until asked to shutdown
  zmq::pollitem_t poll_items[] = {{source_socket, 0, ZMQ_POLLIN, 0}};
  auto stop_tk = worker_threads_[0].get_stop_token();
  while (!stop_tk.stop_requested()) {
    zmq::message_t message;

    // Receive multi-part messages from source and forward to sink
    int more;
    size_t more_size = sizeof(more);
    while (true) {
      zmq::poll(&poll_items[0], 1, 1000);
      if (!poll_items[0].revents & ZMQ_POLLIN) {
        if (more == 1) {
          LOG4CXX_WARN(this->logger_, "Timed out expecting more of multipart message");
        }
        break;
      }

      source_socket.recv(&message);

      source_socket.getsockopt(ZMQ_RCVMORE, &more, &more_size);
      if (more == 1) {
        sink_socket.send(message, ZMQ_SNDMORE);
      } else {
        sink_socket.send(message);
        ++this->messages_received_;
        break;
      }
    }
  }

  source_socket.close();
  sink_socket.close();
}

/** Start the message counter, having received the first message
 *
 */
void MultiPullBroker::start_message_counter() {
  this->messages_received_ = 1;
}

/** Return number of messages received
 *
 */
uint64_t MultiPullBroker::messages_received()
{
  return this->messages_received_;
}

/**
 * Request to stop worker threads and shutdown
 */
void MultiPullBroker::shutdown() {
  for (auto& thr : this->worker_threads_) {
    thr.request_stop();
  }
}
