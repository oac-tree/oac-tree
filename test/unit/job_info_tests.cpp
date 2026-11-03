/******************************************************************************
 * $HeadURL: $
 * $Id: $
 *
 * Project       : SUP oac-tree
 *
 * Description   : Unit test code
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

#include "unit_test_helper.h"

#include <sup/oac-tree/instruction_map.h>
#include <sup/oac-tree/instruction_info_utils.h>
#include <sup/oac-tree/job_info.h>
#include <sup/oac-tree/job_info_utils.h>
#include <sup/oac-tree/constants.h>
#include <sup/oac-tree/variable_utils.h>

#include <sup/oac-tree/sequence_parser.h>

#include <gtest/gtest.h>

using namespace sup::oac_tree;
using namespace sup::oac_tree::Constants;

class JobInfoTest : public ::testing::Test
{
protected:
  JobInfoTest() = default;
  virtual ~JobInfoTest() = default;
};

TEST_F(JobInfoTest, CreateJobInfo)
{
  {
    // Nominal case
    const auto procedure_string =
        sup::UnitTestHelper::CreateProcedureString(kWorkspaceSequenceBody);
    auto proc = ParseProcedureString(procedure_string);
    ASSERT_NE(proc.get(), nullptr);

    // Build job info representation
    auto root = proc->RootInstruction();
    InstructionMap instr_map{root};
    auto job_info = utils::CreateJobInfo(*proc, instr_map);

    EXPECT_EQ(job_info.GetProcedureName(), "Common header");
    EXPECT_EQ(job_info.GetNumberOfVariables(), 3);
    EXPECT_EQ(job_info.GetNumberOfInstructions(), 3);

    // Validate WorkspaceInfo:
    auto ws_info = job_info.GetWorkspaceInfo();
    EXPECT_EQ(ws_info.GetNumberOfVariables(), 3);
    const auto& vars = ws_info.GetVariableInfos();
    ASSERT_EQ(vars.size(), 3);
    {
      // Test first variable info
      EXPECT_EQ(vars[0].first, "one");
      const auto& var_info = vars[0].second;
      EXPECT_EQ(var_info.GetType(), "Local");
      EXPECT_EQ(var_info.GetIndex(), 0u);
      auto var_attributes = var_info.GetAttributes();
      EXPECT_EQ(var_attributes.size(), 3);
    }
    {
      // Test second variable info
      EXPECT_EQ(vars[1].first, "var1");
      const auto& var_info = vars[1].second;
      EXPECT_EQ(var_info.GetType(), "Local");
      EXPECT_EQ(var_info.GetIndex(), 1u);
      auto var_attributes = var_info.GetAttributes();
      EXPECT_EQ(var_attributes.size(), 3);
    }
    {
      // Test third variable info
      EXPECT_EQ(vars[2].first, "var2");
      const auto& var_info = vars[2].second;
      EXPECT_EQ(var_info.GetType(), "Local");
      EXPECT_EQ(var_info.GetIndex(), 2u);
      auto var_attributes = var_info.GetAttributes();
      EXPECT_EQ(var_attributes.size(), 3);
    }
    // Validate InstructionInfo tree
    auto instr_info = job_info.GetRootInstructionInfo();
    // Check root of the InstructionInfo tree
    EXPECT_EQ(instr_info->GetType(), "Sequence");
    std::set<sup::dto::uint32> indices;
    indices.insert(instr_info->GetIndex());
    auto attributes = instr_info->GetAttributes();
    EXPECT_EQ(attributes.size(), 0);

    auto children = instr_info->Children();
    ASSERT_EQ(children.size(), 2);
    {
      // check first child
      auto child = children[0];
      EXPECT_EQ(child->GetType(), "Copy");
      indices.insert(child->GetIndex());
      auto child_attrs = child->GetAttributes();
      EXPECT_EQ(child_attrs.size(), 2);
      EXPECT_EQ(child->Children().size(), 0);
    }
    {
      // check second child
      auto child = children[1];
      EXPECT_EQ(child->GetType(), "Copy");
      indices.insert(child->GetIndex());
      auto child_attrs = child->GetAttributes();
      EXPECT_EQ(child_attrs.size(), 2);
      EXPECT_EQ(child->Children().size(), 0);
    }
    std::set<sup::dto::uint32> expected_indices{0, 1, 2};
    EXPECT_EQ(indices, expected_indices);

    // Test copy
    JobInfo copy{job_info};
    EXPECT_EQ(copy, job_info);

    JobInfo copy2 = job_info;
    EXPECT_EQ(copy2, job_info);
    EXPECT_FALSE(copy2 != copy);

    // Test move
    JobInfo moved{std::move(copy)};
    EXPECT_EQ(moved, job_info);
  }
  {
    // Without instructions: JobInfo without instruction tree
    Procedure proc{};
    InstructionMap instr_map{nullptr};
    auto job_info = utils::CreateJobInfo(proc, instr_map);
    EXPECT_EQ(job_info.GetRootInstructionInfo(), nullptr);
    EXPECT_EQ(job_info.GetNumberOfInstructions(), 0);

    // Copy and move preserve the absence of an instruction tree
    JobInfo copy{job_info};
    EXPECT_EQ(copy.GetRootInstructionInfo(), nullptr);
    EXPECT_EQ(copy, job_info);
    JobInfo moved{std::move(copy)};
    EXPECT_EQ(moved, job_info);
  }
}

TEST_F(JobInfoTest, EmptyJobInfoComparison)
{
  const auto procedure_string = sup::UnitTestHelper::CreateProcedureString(kWorkspaceSequenceBody);
  auto proc = ParseProcedureString(procedure_string);
  ASSERT_NE(proc.get(), nullptr);
  InstructionMap instr_map{proc->RootInstruction()};
  auto job_info = utils::CreateJobInfo(*proc, instr_map);
  const JobInfo no_tree{job_info.GetProcedureName(), job_info.GetWorkspaceInfo(), nullptr};
  EXPECT_NE(no_tree, job_info);
  EXPECT_NE(job_info, no_tree);
}

TEST_F(JobInfoTest, EmptyJobInfoToFromAnyValue)
{
  Procedure proc{};
  InstructionMap instr_map{nullptr};
  auto job_info = utils::CreateJobInfo(proc, instr_map);
  auto job_av = utils::ToAnyValue(job_info);
  EXPECT_TRUE(utils::ValidateJobInfoAnyValue(job_av));
  auto job_info_read_back = utils::ToJobInfo(job_av);
  EXPECT_EQ(job_info_read_back.GetRootInstructionInfo(), nullptr);
  EXPECT_EQ(job_info_read_back, job_info);
}

TEST_F(JobInfoTest, JobInfoToFromAnyValue)
{
  // Construct procedure
  const auto procedure_string = sup::UnitTestHelper::CreateProcedureString(kWorkspaceSequenceBody);
  auto proc = ParseProcedureString(procedure_string);
  ASSERT_NE(proc.get(), nullptr);
  EXPECT_NO_THROW(proc->Setup());

  // Build job info representation
  InstructionMap instr_map{proc->RootInstruction()};
  auto job_info = utils::CreateJobInfo(*proc, instr_map);

  {
    // Correct translation back and forth
    auto job_av = utils::ToAnyValue(job_info);
    auto job_info_read_back = utils::ToJobInfo(job_av);
    EXPECT_EQ(job_info_read_back, job_info);
  }
  {
    // Wrong full name member
    auto job_av = utils::ToAnyValue(job_info);
    job_av[kFullNameFieldName] = sup::dto::EmptyStruct("Should_be_string");
    EXPECT_THROW(utils::ToJobInfo(job_av), InvalidOperationException);
  }
  {
    // Missing workspace member
    auto job_av = utils::ToAnyValue(job_info);
    auto new_job_av = sup::dto::EmptyStruct(kJobInfoType);
    new_job_av.AddMember(kFullNameFieldName, job_av[kFullNameFieldName]);
    new_job_av.AddMember(kInstructionTreeInfoFieldName, job_av[kInstructionTreeInfoFieldName]);
    EXPECT_THROW(utils::ToJobInfo(new_job_av), InvalidOperationException);
  }
  {
    // Missing instruction tree member
    auto job_av = utils::ToAnyValue(job_info);
    auto new_job_av = sup::dto::EmptyStruct(kJobInfoType);
    new_job_av.AddMember(kFullNameFieldName, job_av[kFullNameFieldName]);
    new_job_av.AddMember(kWorkspaceInfoFieldName, job_av[kWorkspaceInfoFieldName]);
    EXPECT_THROW(utils::ToJobInfo(new_job_av), InvalidOperationException);
  }
}
