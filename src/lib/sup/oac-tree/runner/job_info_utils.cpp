/******************************************************************************
 * $HeadURL: $
 * $Id: $
 *
 * Project       : SUP - oac-tree
 *
 * Description   : oac-tree for operational procedures
 *
 * Author        : Walter Van Herck (IO)
 *
 * Copyright (c) : 2010-2026 ITER Organization,
 *                 CS 90 046
 *                 13067 St. Paul-lez-Durance Cedex
 *                 France
 * SPDX-License-Identifier: MIT
 *
 * This file is part of ITER CODAC software.
 * For the terms and conditions of redistribution or use of this software
 * refer to the file LICENSE located in the top level directory
 * of the distribution package.
 ******************************************************************************/

#include <sup/oac-tree/job_info_utils.h>

#include <sup/oac-tree/anyvalue_utils.h>
#include <sup/oac-tree/exceptions.h>
#include <sup/oac-tree/constants.h>
#include <sup/oac-tree/instruction_info_utils.h>
#include <sup/oac-tree/procedure.h>
#include <sup/oac-tree/variable_utils.h>

#include <sup/oac-tree/instruction.h>

namespace sup
{
namespace oac_tree
{
using namespace Constants;

namespace utils
{
JobInfo CreateJobInfo(const Procedure& proc, const InstructionMap& instr_map)
{
  auto fullname = GetProcedureName(proc);
  auto ws_info = CreateWorkspaceInfo(proc.GetWorkspace());
  auto root = proc.RootInstruction();
  std::unique_ptr<InstructionInfo> instr_tree_info;
  if (root != nullptr)
  {
    instr_tree_info = CreateInstructionInfoTree(*root, instr_map);
  }
  return JobInfo{ fullname, ws_info, std::move(instr_tree_info) };
}

JobInfo ToJobInfo(const sup::dto::AnyValue& job_info_anyvalue)
{
  if (!ValidateJobInfoAnyValue(job_info_anyvalue))
  {
    const std::string error = "ToJobInfo(): wrong format of job info AnyValue";
    throw InvalidOperationException(error);
  }
  auto full_name = job_info_anyvalue[kFullNameFieldName].As<std::string>();
  auto ws_info = ToWorkspaceInfo(job_info_anyvalue[kWorkspaceInfoFieldName]);
  std::unique_ptr<InstructionInfo> instr_info_tree;
  const auto& instr_tree_av = job_info_anyvalue[kInstructionTreeInfoFieldName];
  if (!sup::dto::IsEmptyValue(instr_tree_av))
  {
    instr_info_tree = ToInstructionInfoTree(instr_tree_av);
  }
  return JobInfo{ full_name, ws_info, std::move(instr_info_tree) };
}

sup::dto::AnyValue ToAnyValue(const JobInfo& job_info)
{
  auto result = kJobInfoAnyValue;
  result[kFullNameFieldName] = job_info.GetProcedureName();
  result[kWorkspaceInfoFieldName] = ToAnyValue(job_info.GetWorkspaceInfo());
  const auto* root_info = job_info.GetRootInstructionInfo();
  if (root_info != nullptr)
  {
    result[kInstructionTreeInfoFieldName] = ToAnyValueTree(*root_info);
  }
  return result;
}

bool ValidateJobInfoAnyValue(const sup::dto::AnyValue& job_info)
{
  if (!ValidateMemberType(job_info, kFullNameFieldName, sup::dto::StringType))
  {
    return false;
  }
  if (!job_info.HasField(kWorkspaceInfoFieldName))
  {
    return false;
  }
  if (!job_info.HasField(kInstructionTreeInfoFieldName))
  {
    return false;
  }
  return true;
}

}  // namespace utils

}  // namespace oac_tree

}  // namespace sup
