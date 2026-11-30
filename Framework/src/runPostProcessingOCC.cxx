// Copyright 2019-2020 CERN and copyright holders of ALICE O2.
// See https://alice-o2.web.cern.ch/copyright for details of the copyright holders.
// All rights not expressly granted are reserved.
//
// This software is distributed under the terms of the GNU General Public
// License v3 (GPL Version 3), copied verbatim in the file "COPYING".
//
// In applying this license CERN does not waive the privileges and immunities
// granted to it by virtue of its status as an Intergovernmental Organization
// or submit itself to any jurisdiction.

///
/// \file    runPostProcessingOCC.cxx
/// \author  Piotr Konopka
///
/// \brief This is an OCC executable to run postprocessing

#include "QualityControl/PostProcessingRunner.h"
#include "QualityControl/PostProcessingInterface.h"
#include "QualityControl/QcInfoLogger.h"
#include "Framework/ServiceRegistry.h"
#include "QualityControl/WorkflowType.h"

#include <OccInstance.h>
#include <RuntimeControlledObject.h>
#include <boost/program_options.hpp>
#include <Common/Timer.h>
#include <boost/property_tree/ptree_fwd.hpp>

using namespace o2::quality_control::core;
using namespace o2::quality_control::postprocessing;
using namespace AliceO2::Common;
namespace bpo = boost::program_options;

const std::string qcConfigurationKey = "qcConfiguration";

class PostProcessingOCCStateMachine : public RuntimeControlledObject
{
 public:
  PostProcessingOCCStateMachine(std::string id, double period = 1.0)
    : RuntimeControlledObject("Post-processing task runner"), mID(id), mPeriod(period)
  {
    mRunner = std::make_unique<PostProcessingRunner>(id);
  }

  // In all of the methods below we handle exceptions, so we can go into error state - OCC won't do that for us.
  int executeConfigure(const boost::property_tree::ptree& properties) final
  {
    if (mRunner == nullptr) {
      return -1;
    }

    bool success = true;
    try {
      auto config = properties.count(qcConfigurationKey) > 0 ? properties.get_child(qcConfigurationKey) : properties;
      mRunner->init(config, WorkflowType::Standalone);
    } catch (const boost::exception& ex) {
      ILOG(Error, Support) << "Exception caught: " << boost::current_exception_diagnostic_information(true) << ENDM;
      success = false;
    } catch (const std::exception& ex) {
      ILOG(Error, Support) << "Exception caught: " << ex.what() << ENDM;
      success = false;
    } catch (...) {
      ILOG(Error, Support) << "Unknown exception";
      success = false;
    }
    return !success;
  }

  int executeReset() final
  {
    if (mRunner == nullptr) {
      return -1;
    }

    bool success = true;
    try {
      mRunner->reset();
    } catch (const std::exception& ex) {
      ILOG(Error, Support) << "Exception caught: " << ex.what() << ENDM;
      success = false;
    } catch (...) {
      ILOG(Error, Support) << "Unknown exception";
      success = false;
    }
    return !success;
  }

  int executeRecover() final
  {
    mRunner = std::make_unique<PostProcessingRunner>(mID);
    return mRunner == nullptr;
  }

  int executeStart() final
  {
    bool success = true;
    try {
      o2::framework::ServiceRegistry registry;
      mRunner->start(o2::framework::ServiceRegistryRef{ registry, o2::framework::ServiceRegistry::globalDeviceSalt() });
    } catch (const std::exception& ex) {
      ILOG(Error, Support) << "Exception caught: " << ex.what() << ENDM;
      success = false;
    } catch (...) {
      ILOG(Error, Support) << "Unknown exception";
      success = false;
    }

    mRateLimiter.reset(static_cast<int>(mPeriod * 1000000));
    return !success;
  }

  int executeStop() final
  {
    if (mRunner == nullptr) {
      return -1;
    }

    bool success = true;
    try {
      o2::framework::ServiceRegistry registry;
      mRunner->stop(o2::framework::ServiceRegistryRef{ registry, o2::framework::ServiceRegistry::globalDeviceSalt() });
    } catch (const std::exception& ex) {
      ILOG(Error, Support) << "Exception caught: " << ex.what() << ENDM;
      success = false;
    } catch (...) {
      ILOG(Error, Support) << "Unknown exception";
      success = false;
    }
    return !success;
  }

  int executePause() final
  {
    return mRunner == nullptr;
  }

  int executeResume() final
  {
    mRateLimiter.reset(static_cast<int>(mPeriod * 1000000));
    return mRunner == nullptr;
  }

  int executeExit() final
  {
    ILOG(Info, Support) << "executeExit" << ENDM;
    mRunner = nullptr;
    return 0;
  }

  int iterateRunning() final
  {
    if (mRunner == nullptr) {
      return -1;
    }

    bool success = true;
    bool continueRunning = false;
    try {
      continueRunning = mRunner->run();
    } catch (const std::exception& ex) {
      ILOG(Error, Support) << "Exception caught: " << ex.what() << ENDM;
      success = false;
    } catch (...) {
      ILOG(Error, Support) << "Unknown exception";
      success = false;
    }

    while (mRateLimiter.getRemainingTime() < 0) {
      mRateLimiter.increment();
    }
    if (double sleepForUs = 1000000.0 * mRateLimiter.getRemainingTime(); sleepForUs > 0) {
      usleep(sleepForUs);
    }

    return success ? !continueRunning : -1;
  }

  int iterateCheck() final
  {
    if (mRunner == nullptr) {
      return 0;
    }
    return 0;
  }

 private:
  std::unique_ptr<PostProcessingRunner> mRunner = nullptr;
  std::string mID = "";
  double mPeriod = 1.0;
  Timer mRateLimiter;
};

int main(int argc, const char* argv[])
{
  try {
    bpo::options_description desc{ "Options" };
    desc.add_options()                                                                                     //
      ("help,h", "Help screen")                                                                            //
      ("id", bpo::value<std::string>(), "ID of a post processing task to run")                             //
      ("period", bpo::value<double>()->default_value(1.0), "Cycle period of checking triggers in seconds") //
      ("control-port", bpo::value<int>()->default_value(0), "Control port");

    bpo::variables_map vm;
    store(parse_command_line(argc, argv, desc), vm);
    notify(vm);

    QcInfoLogger::setFacility("runPostProcessingOCC");

    if (vm.count("help")) {
      ILOG(Info, Support) << desc << ENDM;
      return 0;
    } else if (vm.count("id") == 0) {
      ILOG(Error, Support) << "No 'name' parameter provided" << ENDM;
      return 1;
    }

    PostProcessingOCCStateMachine stateMachine(vm["id"].as<std::string>(), vm["period"].as<double>());
    OccInstance occ(&stateMachine, vm["control-port"].as<int>());
    occ.wait();
    return 0;

  } catch (const bpo::error& ex) {
    ILOG(Error, Support) << ex.what() << ENDM;
    return 1;
  } catch (const boost::exception& ex) {
    ILOG(Error, Support) << "Exception caught: " << boost::current_exception_diagnostic_information(true) << ENDM;
    return 1;
  }

  return 0;
}
