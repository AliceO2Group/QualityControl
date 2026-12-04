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
/// \file   LateTaskInterface.cxx
/// \author Piotr Konopka
/// \author Barthelemy von Haller
///

#include "QualityControl/LateTaskInterface.h"

namespace o2::quality_control::core
{

LateTaskInterface::LateTaskInterface(ObjectsManager* objectsManager) : mObjectsManager(objectsManager)
{
}

void LateTaskInterface::setObjectsManager(std::shared_ptr<ObjectsManager> objectsManager)
{
  mObjectsManager = objectsManager;
}

std::shared_ptr<ObjectsManager> LateTaskInterface::getObjectsManager() { return mObjectsManager; }

void LateTaskInterface::setMonitoring(const std::shared_ptr<o2::monitoring::Monitoring>& mMonitoring)
{
  LateTaskInterface::mMonitoring = mMonitoring;
}
/*
void LateTaskInterface::setGlobalTrackingDataRequest(std::shared_ptr<o2::globaltracking::DataRequest> request)
{
  mGlobalTrackingDataRequest = std::move(request);
}

const o2::globaltracking::DataRequest* LateTaskInterface::getGlobalTrackingDataRequest() const
{
  return mGlobalTrackingDataRequest.get();
}
*/
/*
void LateTaskInterface::finaliseCCDB(framework::ConcreteDataMatcher& matcher, void* obj)
{
}
*/
void LateTaskInterface::configure(const Activity& activity)
{
  // calls the legacy variant, so that user code overriding only that one keeps working
  configure();
}

void LateTaskInterface::configure()
{
  // noop, override it if you want.
}

} // namespace o2::quality_control::core
