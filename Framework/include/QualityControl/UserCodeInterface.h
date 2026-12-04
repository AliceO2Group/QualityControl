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
/// \file   UserCodeInterface.h
/// \author Barthelemy von Haller
///

#ifndef QUALITYCONTROL_USERCODEINTERFACE_H
#define QUALITYCONTROL_USERCODEINTERFACE_H

#include <string>
#include <map>
#include <Rtypes.h>

#include "QualityControl/Activity.h"
#include "QualityControl/ConditionAccess.h"
#include "QualityControl/CustomParameters.h"
#include "QualityControl/DatabaseInterface.h"

namespace o2::quality_control::core
{

/// \brief  Common interface for Check and Task Interfaces.
///
/// \author Barthelemy von Haller
class UserCodeInterface : public ConditionAccess
{
 public:
  /// Default constructor
  UserCodeInterface() = default;
  /// Destructor
  virtual ~UserCodeInterface() = default;

  /// \brief Set the custom parameters and configure the object.
  ///
  /// Stores the parameters and calls configure(const Activity&).
  /// \param parameters the custom parameters, which may differ depending on the run type and beam type
  /// \param activity the activity known at a given time (e.g. providing run type and beam type for CustomParameters)
  void setCustomParameters(const CustomParameters& parameters, const Activity& activity);

  /// \brief Configure the object.
  ///
  /// Users can use this method to configure their object.
  /// It is called each time mCustomParameters is updated, including the first time it is read.
  /// If the user needs the run type, the beam type or other activity fields to choose the right custom parameters,
  /// they should override configure(const Activity&) instead.
  virtual void configure() = 0;

  /// \brief Configure the object, knowing the Activity.
  ///
  /// Users can override this method to configure their object using the Activity which is known at initialization,
  /// e.g. to retrieve values from mCustomParameters for the actual run type and beam type with
  /// mCustomParameters.at("key", activity).
  /// It is called each time mCustomParameters is updated, including the first time it is read.
  /// The default implementation calls configure(), so overriding configure() alone remains valid.
  virtual void configure(const Activity& activity);

  const std::string& getName() const;
  void setName(const std::string& name);
  void setDatabase(std::unordered_map<std::string, std::string> dbConfig);

 protected:
  CustomParameters mCustomParameters;
  std::string mName;
  std::shared_ptr<o2::quality_control::repository::DatabaseInterface> mDatabase;

  ClassDef(UserCodeInterface, 4)
};

} // namespace o2::quality_control::core

#endif // QUALITYCONTROL_USERCODEINTERFACE_H
