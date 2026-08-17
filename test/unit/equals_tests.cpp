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

#include <sup/oac-tree/exceptions.h>
#include <sup/oac-tree/execution_status.h>
#include <sup/oac-tree/instruction_registry.h>
#include <sup/oac-tree/sequence_parser.h>

#include <gtest/gtest.h>

using namespace sup::oac_tree;

class EqualsTest : public ::testing::Test
{
};

TEST_F(EqualsTest, Setup)
{
  Procedure proc;
  auto instr = GlobalInstructionRegistry().Create("Equals");
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);

  EXPECT_TRUE(instr->AddAttribute("leftVar", "left_var"));
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);
  EXPECT_TRUE(instr->AddAttribute("rightVar", "right_var"));
  EXPECT_NO_THROW(instr->Setup(proc));
}

TEST_F(EqualsTest, Equals_success)
{
  const std::string body{R"(
    <Equals leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint8"}' value='1' />
        <Local name="b" type='{"type":"uint8"}' value='1' />
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(EqualsTest, Equals_failure)
{
  const std::string body{R"(
    <Equals leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint8"}' value='1' />
        <Local name="b" type='{"type":"uint8"}' value='3' />
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc =
      ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  // Should have expect failure in Setup but the exception does not cause SetupImpl to fail ..
  EXPECT_TRUE(
      sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::FAILURE));
}

class EqualsFailureTest : public ::testing::Test
{
};

// Equals fails when the left or right variable is missing.
TEST_F(EqualsFailureTest, MissingVariable)
{
  sup::UnitTestHelper::EmptyUserInterface ui;
  {
    const std::string body{R"(
    <Equals leftVar="missing" rightVar="b"/>
    <Workspace>
        <Local name="b" type='{"type":"uint8"}' value='1' />
    </Workspace>
)"};
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));
    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::FAILURE));
  }
  {
    const std::string body{R"(
    <Equals leftVar="a" rightVar="missing"/>
    <Workspace>
        <Local name="a" type='{"type":"uint8"}' value='1' />
    </Workspace>
)"};
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));
    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::FAILURE));
  }
}
