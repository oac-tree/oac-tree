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

#include <sup/oac-tree/compound_instruction.h>

#include <sup/oac-tree/exceptions.h>
#include <sup/oac-tree/instruction.h>
#include <sup/oac-tree/instruction_registry.h>
#include <sup/oac-tree/job_state_monitor.h>
#include <sup/oac-tree/procedure.h>
#include <sup/oac-tree/sequence_parser.h>
#include <sup/oac-tree/workspace.h>
#include <sup/oac-tree/async_runner.h>
#include <sup/oac-tree/application_utils.h>

#include <gtest/gtest.h>

using namespace sup::oac_tree;

class TestJobStateMonitor : public utils::SimpleJobStateMonitor
{
public:
  TestJobStateMonitor()
    : utils::SimpleJobStateMonitor{}
    , m_breakpoint_updates{}
    , m_ticks{}
  {}
  ~TestJobStateMonitor() = default;

  void OnBreakpointChange(const Instruction*, bool) noexcept override
  {
    ++m_breakpoint_updates;
  }

  void OnProcedureTick(const Procedure& proc) override
  {
    ++m_ticks;
  }

  unsigned int GetBreakpointUpdateCount() const { return m_breakpoint_updates; }
  unsigned int GetTickCount() const { return m_ticks; }
private:
  std::atomic_uint m_breakpoint_updates;
  std::atomic_uint m_ticks;
};

bool WaitForState(JobState state, TestJobStateMonitor& mon, double seconds = 1.0)
{
  return mon.WaitForState(state, seconds);
}

const std::string ReactiveFallbackString =
    R"RAW(<?xml version="1.0" encoding="UTF-8"?>
<Procedure xmlns="http://codac.iter.org/sup/oac-tree" version="1.0"
           name="Trivial procedure for testing purposes"
           xmlns:xs="http://www.w3.org/2001/XMLSchema-instance"
           xs:schemaLocation="http://codac.iter.org/sup/oac-tree oac-tree.xsd">
    <ParallelSequence>
        <ReactiveFallback>
            <ReactiveSequence>
                <Equals leftVar="break" rightVar="one"/>
                <Wait name="Task" timeout="0.2"/>
            </ReactiveSequence>
            <Wait name="AlternativeTask" timeout="10.0"/>
        </ReactiveFallback>
        <Sequence>
            <Wait timeout="0.2" />
            <Copy inputVar="one" outputVar="break"/>
        </Sequence>
    </ParallelSequence>
    <Workspace>
        <Local name="break" type='{"type":"uint32"}' value="0"/>
        <Local name="zero" type='{"type":"uint32"}' value="0"/>
        <Local name="one" type='{"type":"uint32"}' value="1"/>
    </Workspace>
</Procedure>
)RAW";

class ReactiveFallbackTest : public ::testing::Test
{
};

TEST_F(ReactiveFallbackTest, ReactiveProcedure)
{
  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(ReactiveFallbackString);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(ReactiveFallbackTest, Setup)
{
  auto reactive_fb = GlobalInstructionRegistry().Create("ReactiveFallback");
  ASSERT_NE(reactive_fb.get(), nullptr);
  EXPECT_TRUE(reactive_fb->ChildInstructions().empty());

  auto child = GlobalInstructionRegistry().Create("Wait");
  EXPECT_TRUE(child->AddAttribute("timeout", "1.0"));
  EXPECT_TRUE(AppendChildInstruction(*reactive_fb, std::move(child)));
  EXPECT_FALSE(reactive_fb->ChildInstructions().empty());

  Procedure proc;
  EXPECT_NO_THROW(reactive_fb->Setup(proc));
}

TEST_F(ReactiveFallbackTest, RequireNextInstruction)
{
  auto reactive_fb = GlobalInstructionRegistry().Create("ReactiveFallback");
  auto child2 = GlobalInstructionRegistry().Create("Fail");
  EXPECT_TRUE(AppendChildInstruction(*reactive_fb, std::move(child2)));
  // Wait instead of Succeed: succeeding immediately would prevent reaching the paused state
  auto child = GlobalInstructionRegistry().Create("Wait");
  EXPECT_TRUE(child->AddAttribute("timeout", "0.05"));
  EXPECT_TRUE(AppendChildInstruction(*reactive_fb, std::move(child)));

  Procedure proc;
  proc.PushInstruction(std::move(reactive_fb));
  EXPECT_EQ(proc.GetInstructionCount(), 1);

  sup::UnitTestHelper::MockUI ui;
  TestJobStateMonitor monitor;
  AsyncRunner runner(proc, ui, monitor);

  EXPECT_TRUE(WaitForState(JobState::kInitial, monitor));
  runner.Start();
  runner.Pause();
  EXPECT_TRUE(WaitForState(JobState::kPaused, monitor));
  runner.Start();
  EXPECT_TRUE(WaitForState(JobState::kSucceeded, monitor, 2));
}

TEST_F(ReactiveFallbackTest, TestAppMonitor)
{
  auto reactive_fb = GlobalInstructionRegistry().Create("ReactiveFallback");
  auto child2 = GlobalInstructionRegistry().Create("Fail");
  EXPECT_TRUE(AppendChildInstruction(*reactive_fb, std::move(child2)));
  // Wait instead of Succeed: succeeding immediately would prevent reaching the paused state
  auto child = GlobalInstructionRegistry().Create("Wait");
  EXPECT_TRUE(child->AddAttribute("timeout", "0.05"));
  EXPECT_TRUE(AppendChildInstruction(*reactive_fb, std::move(child)));

  Procedure proc;
  proc.PushInstruction(std::move(reactive_fb));
  EXPECT_EQ(proc.GetInstructionCount(), 1);

  sup::UnitTestHelper::MockUI ui;
  TestJobStateMonitor monitor;
  AsyncRunner runner(proc, ui, monitor);

  EXPECT_NO_THROW(monitor.OnBreakpointChange(child.get(), false));
  EXPECT_NO_THROW(monitor.OnProcedureTick(proc));

  EXPECT_TRUE(WaitForState(JobState::kInitial, monitor));
  runner.Start();
  runner.Pause();
  EXPECT_TRUE(WaitForState(JobState::kPaused, monitor));
  EXPECT_EQ(monitor.GetCurrentState(), JobState::kPaused);
  runner.Start();
  EXPECT_TRUE(monitor.WaitForFinished() == JobState::kSucceeded);
}
