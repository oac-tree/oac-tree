/******************************************************************************
 * $HeadURL: $
 * $Id: $
 *
 * Project       : SUP oac-tree
 *
 * Description   : Unit test code
 *
 * Author        : Marcelo Mariano (External)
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

#include <gtest/gtest.h>
#include <sup/oac-tree/constants.h>
#include <sup/oac-tree/exceptions.h>
#include <sup/oac-tree/instruction.h>
#include <sup/oac-tree/instruction_registry.h>
#include <sup/oac-tree/instruction_utils.h>

#include <sup/dto/basic_scalar_types.h>

using namespace sup::oac_tree;

class InstructionUtilsTest : public ::testing::Test
{
};

// A negative timeout is rejected.
TEST_F(InstructionUtilsTest, ConvertToTimeoutNanosecondsRejectsNegative)
{
  sup::dto::uint64 timeout_ns{42};
  EXPECT_FALSE(instruction_utils::ConvertToTimeoutNanoseconds(-1.0, timeout_ns));
}

// A timeout above the supported maximum is rejected.
TEST_F(InstructionUtilsTest, ConvertToTimeoutNanosecondsRejectsAboveMax)
{
  sup::dto::uint64 timeout_ns{42};
  EXPECT_FALSE(instruction_utils::ConvertToTimeoutNanoseconds(
      instruction_utils::kMaxTimeoutSeconds * 2.0, timeout_ns));
}

// A valid timeout is converted to nanoseconds.
TEST_F(InstructionUtilsTest, ConvertToTimeoutNanosecondsAcceptsValid)
{
  sup::dto::uint64 timeout_ns{0};
  EXPECT_TRUE(instruction_utils::ConvertToTimeoutNanoseconds(1.5, timeout_ns));
  EXPECT_EQ(timeout_ns, 1500000000u);
}

// Requesting variable names from a missing attribute throws.
TEST_F(InstructionUtilsTest, VariableNamesFromAttributeThrowsWhenMissing)
{
  auto instr = GlobalInstructionRegistry().Create("Wait");
  ASSERT_TRUE(instr.get() != nullptr);
  EXPECT_THROW(instruction_utils::VariableNamesFromAttribute(
                   *instr, Constants::VARIABLE_NAMES_ATTRIBUTE_NAME),
               InstructionSetupException);
}
