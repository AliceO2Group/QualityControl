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
/// \file   CheckInterface.h
/// \author Barthelemy von Haller
///

#ifndef QC_CHECKER_CHECKINTERFACE_H
#define QC_CHECKER_CHECKINTERFACE_H

#include "QualityControl/DatabaseInterface.h"
#include "QualityControl/Quality.h"
#include "QualityControl/UserCodeInterface.h"
#include "QualityControl/Activity.h"

#include "QualityControl/QCInputs.h"

namespace o2::quality_control::core
{
class Activity;
class MonitorObject;

} // namespace o2::quality_control::core

using namespace o2::quality_control::core;

namespace o2::quality_control::checker
{

/// \brief  Skeleton of a check.
///
/// \author Barthelemy von Haller
class CheckInterface : public core::UserCodeInterface
{
 public:
  /// Default constructor
  CheckInterface() = default;
  /// Destructor
  virtual ~CheckInterface() = default;

  /// \brief Returns the quality associated with these objects.
  /// \deprecated This function won't be deleted in future releases for compatibility reasons but users should
  ///             use check(const Data&) for any new Checks.
  ///
  /// @param moMap A map of the the MonitorObjects to check and their full names (i.e. <task_name>/<mo name>) as keys.
  /// @return The quality associated with these objects.
  virtual core::Quality check(std::map<std::string, std::shared_ptr<core::MonitorObject>>* moMap);

  /// \brief Returns the quality associated with these objects.
  ///
  /// @param data An object with any type of data possible accesible via full names (i.e. <task_name>/<mo name> in case of MOs) as keys.
  /// @return The quality associated with these objects.
  virtual core::Quality check(const core::QCInputs& data);

  /// \brief Modify the aspect of the plot.
  ///
  /// Modify the aspect of the plot.
  /// It is usually based on the result of the check (passed as quality)
  ///
  /// @param mo          The MonitorObject to beautify.
  /// @param checkResult The quality returned by the check. It is not the same as the quality of the mo
  ///                    as the latter represents the combination of all the checks the mo passed. This
  ///                    parameter is to be used to pass the result of the check of the same class.
  virtual void beautify(std::shared_ptr<core::MonitorObject> mo, core::Quality checkResult) = 0;

  /// \brief Reset the state of this Check.
  ///
  /// This method should reset the state, if any, of the Check implemented here.
  /// It will typically be called in between runs.
  /// For example, if you have counters or you keep the state of an object from one call to the other,
  /// then this should be reset here.
  virtual void reset(); // not fully abstract because we don't want to change all the existing subclasses

  virtual void startOfActivity(const core::Activity& activity); // not fully abstract because we don't want to change all the existing subclasses
  virtual void endOfActivity(const core::Activity& activity);   // not fully abstract because we don't want to change all the existing subclasses

 protected:
  /// \brief Configure the object, called each time mCustomParameters is updated (including the first time).
  ///
  /// This is the recommended method to override. The activity (e.g. run type and beam type) is provided so that
  /// the custom parameters for the right run and beam type can be selected, e.g. with mCustomParameters.at("key", activity).
  virtual void configure(const core::Activity& activity) override;

  /// \brief Legacy variant of configure(const Activity&), which does not receive the activity.
  /// It is still called by the default implementation of configure(const Activity&), so existing code keeps working.
  virtual void configure() override;

  /// \brief Retrieve a reference plot at the provided path, matching the give activity and for the provided run.
  /// the activity is the current one, while the run number is the reference run.
  ///
  /// \param path path to the object (no provenance)
  /// \param referenceActivity Reference activity (usually a copy of the current activity with a different run number)
  /// \return
  std::shared_ptr<MonitorObject> retrieveReference(std::string path, Activity referenceActivity);

  ClassDef(CheckInterface, 6)
};

} // namespace o2::quality_control::checker

#endif /* QC_CHECKER_CHECKINTERFACE_H */
