#pragma once

#include "nct_core/exceptions.hpp"
#include "nct_core/utils/uuid.hpp"
#include "nct_core/task.hpp"

namespace nct {

class PipelineError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

// Superclass for errors regarding the analyzed streams
class SourceError : public PipelineError {
 public:
  UUID stream_id;
};

class SourceNotKnownError : public SourceError {};

class SourceAlreadyRegistered : public SourceError {};

class StreamAnalyticError : public PipelineError {
  UUID stream_id;
  AnalyticTask task;
};

class TaskAlreadyEnabled : public StreamAnalyticError {
  using StreamAnalyticError::StreamAnalyticError;
};

class TaskNotEnabled : public StreamAnalyticError {
  using StreamAnalyticError::StreamAnalyticError;
};

class TaskNotAvailable : public StreamAnalyticError {
  using StreamAnalyticError::StreamAnalyticError;
};

class RTSPOutputStreamError : public PipelineError {
 public:
  UUID stream_id;
  AnalyticTask task;

  RTSPOutputStreamError(const UUID &stream_id, AnalyticTask task) :
      PipelineError("Output stream error"), stream_id(stream_id), task(task) {}
};

class RTSPOutputAlreadyEnabled : public RTSPOutputStreamError {
  using RTSPOutputStreamError::RTSPOutputStreamError;
};

class RTSPOutputSourceNotKnown : public RTSPOutputStreamError {
  using RTSPOutputStreamError::RTSPOutputStreamError;
};

}