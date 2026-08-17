/******************************************************************************
 * $HeadURL: $
 * $Id: $
 *
 * Project       : SUP oac-tree
 *
 * Description   : Unit test code
 *
 * Author        : Ricardo Torres (EXT)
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

class GreaterThanTest : public ::testing::Test
{
};

class GreaterThanOrEqualTest : public ::testing::Test
{
};

class LessThanTest : public ::testing::Test
{
};

class LessThanOrEqualTest : public ::testing::Test
{
};

TEST_F(GreaterThanTest, Setup)
{
  Procedure proc;
  auto instr = GlobalInstructionRegistry().Create("GreaterThan");
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);

  EXPECT_TRUE(instr->AddAttribute("leftVar", "left_var"));
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);
  EXPECT_TRUE(instr->AddAttribute("rightVar", "right_var"));
  EXPECT_NO_THROW(instr->Setup(proc));
}

TEST_F(GreaterThanTest, Success)
{
  const std::string body{R"(
    <GreaterThan leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='15' />
        <Local name="b" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::SUCCESS));
}

TEST_F(GreaterThanTest, MixedSignedness)
{
  {
    // uint8 and int16
    const std::string body{R"(
      <GreaterThan leftVar="a" rightVar="b"/>
      <Workspace>
          <Local name="a" type='{"type":"uint8"}' value='0' />
          <Local name="b" type='{"type":"int16"}' value='-1' />
      </Workspace>
      )"};

    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::SUCCESS));
  }
  {
    // int32 and uint16
    const std::string body{R"(
      <GreaterThan leftVar="a" rightVar="b"/>
      <Workspace>
          <Local name="a" type='{"type":"int32"}' value='500' />
          <Local name="b" type='{"type":"uint16"}' value='300' />
      </Workspace>
      )"};

    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::SUCCESS));
  }
}

TEST_F(GreaterThanTest, Failure)
{
  {
    const std::string body{R"(
    <GreaterThan leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='4' />
        <Local name="b" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"};

    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::FAILURE));
  }
  {
    const std::string body{R"(
    <GreaterThan leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='4' />
        <Local name="b" type='{"type":"uint64"}' value='4' />
    </Workspace>
)"};

    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::FAILURE));
  }
}

TEST_F(GreaterThanOrEqualTest, EqualSuccess)
{
  const std::string body{R"(
    <GreaterThanOrEqual leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='4' />
        <Local name="b" type='{"type":"uint64"}' value='4' />
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::SUCCESS));
}

TEST_F(LessThanTest, Setup)
{
  Procedure proc;
  auto instr = GlobalInstructionRegistry().Create("LessThan");
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);

  EXPECT_TRUE(instr->AddAttribute("leftVar", "left_var"));
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);
  EXPECT_TRUE(instr->AddAttribute("rightVar", "right_var"));
  EXPECT_NO_THROW(instr->Setup(proc));
}

TEST_F(LessThanTest, Success)
{
  const std::string body{R"(
    <LessThan leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"float64"}' value='5' />
        <Local name="b" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::SUCCESS));
}

TEST_F(LessThanTest, MixedSignedness)
{
  {
    // uint8 and int16
    const std::string body{R"(
      <LessThan leftVar="a" rightVar="b"/>
      <Workspace>
          <Local name="a" type='{"type":"uint8"}' value='30' />
          <Local name="b" type='{"type":"int16"}' value='2000' />
      </Workspace>
      )"};

    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::SUCCESS));
  }
  {
    // int32 and uint16
    const std::string body{R"(
      <LessThan leftVar="a" rightVar="b"/>
      <Workspace>
          <Local name="a" type='{"type":"int32"}' value='-70' />
          <Local name="b" type='{"type":"uint16"}' value='300' />
      </Workspace>
      )"};

    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::SUCCESS));
  }
}

TEST_F(LessThanTest, Failure)
{
  {
    const std::string body{R"(
    <LessThan leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='24' />
        <Local name="b" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"};

    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::FAILURE));
  }
  {
    const std::string body{R"(
    <LessThan leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='24' />
        <Local name="b" type='{"type":"uint64"}' value='24' />
    </Workspace>
)"};

    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

    ASSERT_TRUE(proc.get() != nullptr);
    EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::FAILURE));
  }
}

TEST_F(LessThanOrEqualTest, EqualSuccess)
{
  const std::string body{R"(
    <LessThanOrEqual leftVar="a" rightVar="b"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='24' />
        <Local name="b" type='{"type":"uint64"}' value='24' />
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::SUCCESS));
}

class ComparisonFailureTest : public ::testing::Test
{
protected:
  // Runs a comparison instruction and expects it to fail.
  static bool ExecuteAndExpectFailure(const std::string& body)
  {
    sup::UnitTestHelper::EmptyUserInterface ui;
    auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));
    if (proc.get() == nullptr)
    {
      return false;
    }
    return sup::UnitTestHelper::TryAndExecute(proc, ui, ExecutionStatus::FAILURE);
  }
};

// Comparison fails when the left variable is missing.
TEST_F(ComparisonFailureTest, GreaterThanMissingVariable)
{
  EXPECT_TRUE(ExecuteAndExpectFailure(R"(
    <GreaterThan leftVar="missing" rightVar="b"/>
    <Workspace>
        <Local name="b" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"));
  EXPECT_TRUE(ExecuteAndExpectFailure(R"(
    <GreaterThan leftVar="a" rightVar="missing"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"));
}

// Comparison fails when the left variable is missing.
TEST_F(ComparisonFailureTest, GreaterThanOrEqualMissingVariable)
{
  EXPECT_TRUE(ExecuteAndExpectFailure(R"(
    <GreaterThanOrEqual leftVar="missing" rightVar="b"/>
    <Workspace>
        <Local name="b" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"));
  EXPECT_TRUE(ExecuteAndExpectFailure(R"(
    <GreaterThanOrEqual leftVar="a" rightVar="missing"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"));
}

// Comparison fails when the left variable is missing.
TEST_F(ComparisonFailureTest, LessThanMissingVariable)
{
  EXPECT_TRUE(ExecuteAndExpectFailure(R"(
    <LessThan leftVar="missing" rightVar="b"/>
    <Workspace>
        <Local name="b" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"));
  EXPECT_TRUE(ExecuteAndExpectFailure(R"(
    <LessThan leftVar="a" rightVar="missing"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"));
}

// Comparison fails when the left variable is missing.
TEST_F(ComparisonFailureTest, LessThanOrEqualMissingVariable)
{
  EXPECT_TRUE(ExecuteAndExpectFailure(R"(
    <LessThanOrEqual leftVar="missing" rightVar="b"/>
    <Workspace>
        <Local name="b" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"));
  EXPECT_TRUE(ExecuteAndExpectFailure(R"(
    <LessThanOrEqual leftVar="a" rightVar="missing"/>
    <Workspace>
        <Local name="a" type='{"type":"uint64"}' value='10' />
    </Workspace>
)"));
}
