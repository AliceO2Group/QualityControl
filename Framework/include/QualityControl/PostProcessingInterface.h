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
/// \file   PostProcessingInterface.h
/// \author Piotr Konopka
///

#ifndef QUALITYCONTROL_POSTPROCESSINTERFACE_H
#define QUALITYCONTROL_POSTPROCESSINTERFACE_H

#include <string>
#include <boost/property_tree/ptree_fwd.hpp>
#include "QualityControl/Triggers.h"
#include "QualityControl/ObjectsManager.h"
#include "QualityControl/UserCodeInterface.h"
#include <Framework/ServiceRegistryRef.h>

namespace o2::quality_control::postprocessing
{

/// \brief  Skeleton of a post-processing task.
///
/// Abstract class defining the skeleton and the common interface of a post-processing task.
/// It is therefore the parent class of any post-processing task.
/// It is responsible for retrieving, processing and storing the data, mainly from and to QC repository.
///
/// \author Piotr Konopka
class PostProcessingInterface : public core::UserCodeInterface
{
 public:
  PostProcessingInterface() = default;
  virtual ~PostProcessingInterface() = default;

  /// \brief Configure the task with custom parameters, optional for PostProcessingInterface
  ///
  /// This is the recommended method to override. The activity (e.g. run type and beam type) is provided so that
  /// the custom parameters for the right run and beam type can be selected, e.g. with mCustomParameters.at("key", activity).
  /// For tasks running outside of DPL, the activity comes from the configuration file.
  /// It is called each time mCustomParameters is updated, including the first time it is read.
  virtual void configure(const core::Activity& activity) override;

  /// \brief Legacy variant of configure(const Activity&), which does not receive the activity.
  /// It is still called by the default implementation of configure(const Activity&), so existing code keeps working.
  virtual void configure() override;

  /// \brief Configuration of a post-processing task.
  /// Configuration of a post-processing task. Can be overridden if user wants to retrieve the configuration of the task.
  /// \param config boost property with the full QC configuration file
  virtual void configure(const boost::property_tree::ptree& config);

  /// \brief Initialization of a post-processing task.
  /// Initialization of a post-processing task. User receives a Trigger which caused the initialization and a service
  /// registry with singleton interfaces.
  /// \param trigger  Trigger which caused the initialization, for example Trigger::SOR
  /// \param services Interface containing optional interfaces, for example DatabaseInterface
  virtual void initialize(Trigger trigger, framework::ServiceRegistryRef services) = 0;

  /// \brief Update of a post-processing task.
  /// Update of a post-processing task. User receives a Trigger which caused the update and a service
  /// registry with singleton interfaces.
  /// \param trigger  Trigger which caused the initialization, for example Trigger::Period
  /// \param services Interface containing optional interfaces, for example DatabaseInterface
  virtual void update(Trigger trigger, framework::ServiceRegistryRef services) = 0;

  /// \brief Finalization of a post-processing task.
  /// Finalization of a post-processing task. User receives a Trigger which caused the finalization and a service
  /// registry with singleton interfaces.
  /// \param trigger  Trigger which caused the initialization, for example Trigger::EOR
  /// \param services Interface containing optional interfaces, for example DatabaseInterface
  virtual void finalize(Trigger trigger, framework::ServiceRegistryRef services) = 0;

  void setObjectsManager(std::shared_ptr<core::ObjectsManager> objectsManager);
  void setID(const std::string& id);
  [[nodiscard]] const std::string& getID() const;

 protected:
  std::shared_ptr<core::ObjectsManager> getObjectsManager();

 private:
  std::string mID;
  std::shared_ptr<core::ObjectsManager> mObjectsManager;
};

} // namespace o2::quality_control::postprocessing

#endif //QUALITYCONTROL_POSTPROCESSINTERFACE_H
