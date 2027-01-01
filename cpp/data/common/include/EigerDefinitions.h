/*
 * EigerDefinitions.h
 *
 *  Created on: 6 Apr 2017
 *      Author: Matt Taylor
 */

#ifndef INCLUDE_EIGERDEFINITIONS_H_
#define INCLUDE_EIGERDEFINITIONS_H_

#include <stdint.h>
#include "version.h"

namespace Eiger
{

  // Eiger constants
  constexpr static std::string_view STREAM_PORT_NUMBER = "31001";

  constexpr static std::string_view SERIES_KEY = "series_number";

  constexpr static std::string_view ACQUISITION_ID_KEY = "acqID";

  constexpr static std::string_view END_STREAM_MESSAGE = "{\"htype\": \"dseries_end-1.0\", \"series\": 1}";

  // EigerFan related constants
  const int MORE_MESSAGES = 1;
  const int RECEIVE_HWM = 10000;
  const int SEND_HWM = 10000;
  const int WORKER_HWM = 10000;   // High water mark for the worker threads
  const int LINGER_TIMEOUT = 100; // Socket linger timeout in milliseconds

  static constexpr std::string_view CONTROL_CMD_KEY = "msg_val";
  static constexpr std::string_view CONTROL_ID_KEY = "id";
  static constexpr std::string_view CONTROL_PARAM_KEY = "params";

  static constexpr std::string_view CONTROL_STATUS = "status";
  static constexpr std::string_view CONTROL_REQ_CONFIG = "request_configuration";
  static constexpr std::string_view CONTROL_REQ_VERSION = "request_version";
  static constexpr std::string_view CONTROL_REQ_COMMANDS = "request_commands";
  static constexpr std::string_view CONTROL_CONFIGURE = "configure";
  static constexpr std::string_view CONTROL_KILL = "kill";
  static constexpr std::string_view CONTROL_CLOSE = "close";
  static constexpr std::string_view CONTROL_OFFSET = "offset";
  static constexpr std::string_view CONTROL_ACQ_ID = "acqid";
  static constexpr std::string_view CONTROL_FWD_STREAM = "forward_stream";
  static constexpr std::string_view CONTROL_DEV_SHM_CACHE = "dev_shm_cache";
  static constexpr std::string_view CONTROL_BLOCK_SIZE = "block_size";

  static constexpr std::string_view CONTROL_RESPONSE_OK = "{\"msg_type\":\"ack\",\"msg_val\":\"configure\", \"params\": {}}";
  static constexpr std::string_view CONTROL_RESPONSE_UNABLE = "{\"msg_type\":\"nack\",\"msg_val\":\"configure\", \"params\": {\"error\":\"Unable to process control command\"}}";
  static constexpr std::string_view CONTROL_RESPONSE_NOPARAM = "{\"msg_type\":\"nack\",\"msg_val\":\"configure\", \"params\": {\"error\":\"No parameter\"}}";
  static constexpr std::string_view CONTROL_RESPONSE_NOCFGPARAM = "{\"msg_type\":\"nack\",\"msg_val\":\"configure\", \"params\": {\"error\":\"No recognised configure parameter\"}}";

  enum EigerFanState
  {
    WAITING_CONSUMERS,
    WAITING_STREAM,
    DSTR_HEADER,
    DSTR_IMAGE,
    DSTR_END,
    KILL_REQUESTED
  };

  static constexpr std::string_view STATE_WAITING_CONSUMERS = "WAITING_CONSUMERS";
  static constexpr std::string_view STATE_WAITING_STREAM = "WAITING_STREAM";
  static constexpr std::string_view STATE_DSTR_HEADER = "DSTR_HEADER";
  static constexpr std::string_view STATE_DSTR_IMAGE = "DSTR_IMAGE";
  static constexpr std::string_view STATE_DSTR_END = "DSTR_END";
  static constexpr std::string_view STATE_KILL_REQUESTED = "KILL_REQUESTED";

  static const std::string DEV_SHM_PATH = "/dev/shm/eiger";

  enum EigerMessageType
  {
    GLOBAL_HEADER_NONE,
    GLOBAL_HEADER_CONFIG,
    GLOBAL_HEADER_FLATFIELD,
    GLOBAL_HEADER_MASK,
    GLOBAL_HEADER_COUNTRATE,
    GLOBAL_HEADER_APPENDIX,
    IMAGE_DATA,
    IMAGE_APPENDIX,
    END_OF_STREAM
  };

  enum EigerMessageParentType
  {
    PARENT_MESSAGE_TYPE_GLOBAL,
    PARENT_MESSAGE_TYPE_IMAGE_DATA,
    PARENT_MESSAGE_TYPE_END
  };
}

#endif /* INCLUDE_EIGERDEFINITIONS_H_ */
