/*
 *  Created on: 18/08/2023
 *      Author: Gary Yendell
 */

#ifndef MULTIPULLBROKER_H
#define MULTIPULLBROKER_H


#include <atomic>
#include <vector>
#include <thread>

#include <boost/shared_ptr.hpp>

#include <log4cxx/logger.h>
#include "zmq/zmq.hpp"

class MultiPullBroker {

public:
  MultiPullBroker(
    std::string_view sink_endpoint,
    int thread_count
  );
  ~MultiPullBroker();

  void connect(std::string& endpoint, void* inproc_context);
  void start_message_counter();
  uint64_t messages_received();
  void shutdown();

protected:

private:
  log4cxx::LoggerPtr logger_;

  std::vector<std::jthread> worker_threads_;
  std::string_view sink_endpoint_;
  zmq::context_t* inproc_context_;
  std::atomic<std::uint64_t> messages_received_;

  void worker_loop(std::string& endpoint);

};

#endif // MULTIPULLBROKER_H
