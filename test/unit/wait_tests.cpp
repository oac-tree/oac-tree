/******************************************************************************
 * $HeadURL: $
 * $Id: $
 *
 * Project       : SUP oac-tree
 *
 * Description   : Unit test code
 *
 * Author        : B.Bauvir (IO)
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

#include <sup/oac-tree/instructions/wait.h>

#include "unit_test_helper.h"

#include <sup/oac-tree/exceptions.h>
#include <sup/oac-tree/instruction_registry.h>

#include <gtest/gtest.h>

#include <algorithm>

using namespace sup::oac_tree;

using sup::UnitTestHelper::TryAndExecute;

class WaitTest : public ::testing::Test
{
};

TEST_F(WaitTest, Setup)
{
  Procedure proc;
  {
    // No attributes
    auto instr = GlobalInstructionRegistry().Create("Wait");
    EXPECT_NO_THROW(instr->Setup(proc));
  }
  {
    // Correct timeout and blocking attribute
    auto instr = GlobalInstructionRegistry().Create("Wait");
    EXPECT_NO_THROW(instr->Setup(proc));
    EXPECT_TRUE(instr->AddAttribute("timeout", "1.0"));
    EXPECT_TRUE(instr->AddAttribute("blocking", "true"));
    EXPECT_NO_THROW(instr->Setup(proc));
  }
  {
    // Wrong type of timeout attribute
    auto instr = GlobalInstructionRegistry().Create("Wait");
    EXPECT_NO_THROW(instr->Setup(proc));
    EXPECT_TRUE(instr->AddAttribute("timeout", "five"));
    EXPECT_THROW(instr->Setup(proc), InstructionSetupException);
  }
  {
    // Wrong type of blocking attribute
    auto instr = GlobalInstructionRegistry().Create("Wait");
    EXPECT_NO_THROW(instr->Setup(proc));
    EXPECT_TRUE(instr->AddAttribute("blocking", "maybe"));
    EXPECT_THROW(instr->Setup(proc), InstructionSetupException);
  }
}

TEST_F(WaitTest, InitialState)
{
  Wait instruction;
  EXPECT_EQ(instruction.ChildrenCount(), 0);

  EXPECT_FALSE(instruction.InsertInstruction(nullptr, 0));
  EXPECT_FALSE(instruction.TakeInstruction(0));
}

TEST_F(WaitTest, Registration)
{
  auto existing_names = GlobalInstructionRegistry().RegisteredInstructionNames();

  auto it = std::find(existing_names.begin(), existing_names.end(), "Wait");
  EXPECT_TRUE(it != existing_names.end());
}

TEST_F(WaitTest, Success)
{
  const std::string procedure_body{
R"RAW(
  <Wait/>
  <Workspace/>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body));
}

TEST_F(WaitTest, BlockingSuccess)
{
  const std::string procedure_body{
R"RAW(
  <Wait blocking="true"/>
  <Workspace/>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body));
}

TEST_F(WaitTest, SuccessWithTimeout)
{
  const std::string procedure_body{
R"RAW(
  <Wait timeout="0.1"/>
  <Workspace/>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body));
}

TEST_F(WaitTest, BlockingSuccessWithTimeout)
{
  const std::string procedure_body{
R"RAW(
  <Wait timeout="0.1" blocking="true"/>
  <Workspace/>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body));
}

TEST_F(WaitTest, VariableTimeout)
{
  const std::string procedure_body{
R"RAW(
  <Wait timeout="@mytimeout"/>
  <Workspace>
    <Local name="mytimeout" type='{"type":"float64"}' value='0.1'/>
  </Workspace>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body));
}

TEST_F(WaitTest, BlockingVariableTimeout)
{
  const std::string procedure_body{
R"RAW(
  <Wait timeout="@mytimeout" blocking="true"/>
  <Workspace>
    <Local name="mytimeout" type='{"type":"float64"}' value='0.1'/>
  </Workspace>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body));
}

TEST_F(WaitTest, VariableTimeoutWrongType)
{
  const std::string procedure_body{
R"RAW(
  <Wait timeout="@mytimeout"/>
  <Workspace>
    <Local name="mytimeout" type='{"type":"string"}' value='"1.0"'/>
  </Workspace>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body, ExecutionStatus::FAILURE));
}

TEST_F(WaitTest, VariableTimeoutNotPresent)
{
  const std::string procedure_body{
R"RAW(
  <Wait timeout="@mytimeout"/>
  <Workspace>
  </Workspace>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body, ExecutionStatus::FAILURE));
}

// A timeout value outside the supported limits makes the instruction fail.
TEST_F(WaitTest, TimeoutOutOfRangeFails)
{
  const std::string procedure_body{
R"RAW(
  <Wait timeout="-1.0"/>
  <Workspace>
  </Workspace>
)RAW"};
  EXPECT_TRUE(TryAndExecute(procedure_body, ExecutionStatus::FAILURE));
}
