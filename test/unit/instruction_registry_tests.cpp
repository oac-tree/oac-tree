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

#include <sup/oac-tree/instruction_registry.h>

#include <sup/oac-tree/constants.h>
#include <sup/oac-tree/exceptions.h>
#include <sup/oac-tree/instruction.h>
#include <sup/oac-tree/sequence_parser.h>

#include <sup/oac-tree/instructions/all_instructions.h>

#include <gtest/gtest.h>

#include <algorithm>

using namespace sup::oac_tree;

class TestInstruction : public Instruction
{
public:
  TestInstruction() : Instruction(TestInstruction::Type) {}
  static const std::string Type;

private:
  ExecutionStatus ExecuteSingleImpl(UserInterface&, Workspace&) override
  {
    return ExecutionStatus::SUCCESS;
  }
};

template <>
DocumentationEntry sup::oac_tree::InstructionDocFor<TestInstruction>()
{
  DocumentationEntry doc{{
    { Constants::INSTR_DOC_DESCRIPTION, "TEST" }
  }};
  return doc;
}

const std::string TestInstruction::Type = "TestInstruction";

class InstructionRegistryTest : public ::testing::Test
{
};

TEST_F(InstructionRegistryTest, RegisterInstruction)
{
  // Copy global registry
  auto registry = GlobalInstructionRegistry();
  // no such name
  auto registered_names = registry.RegisteredInstructionNames();
  auto it = std::find(registered_names.begin(), registered_names.end(), TestInstruction::Type);
  EXPECT_TRUE(it == registered_names.end());

  // not possible to create instruction
  EXPECT_THROW(registry.Create(TestInstruction::Type),
               InvalidOperationException);

  // registration
  EXPECT_TRUE(RegisterInstruction<TestInstruction>(registry));

  // second registration with the same name is not allowed
  EXPECT_THROW(RegisterInstruction<TestInstruction>(registry), InvalidOperationException);

  // there is a name
  registered_names = registry.RegisteredInstructionNames();
  it = std::find(registered_names.begin(), registered_names.end(), TestInstruction::Type);
  EXPECT_FALSE(it == registered_names.end());

  // can create instruction
  auto inst = registry.Create(TestInstruction::Type);
  EXPECT_TRUE(static_cast<bool>(inst));

  // Documentation object is as expected
  const auto doc = registry.GetDocumentation(TestInstruction::Type);
  const auto doc_fields = doc.GetFieldNames();
  ASSERT_GE(doc_fields.size(), 1);
  EXPECT_EQ(doc.GetField(Constants::INSTR_DOC_DESCRIPTION), "TEST");
}

TEST_F(InstructionRegistryTest, BaseInstructions)
{
  const auto registered_names = GlobalInstructionRegistry().RegisteredInstructionNames();
  const std::vector<std::string> ignore_list{ "Counter" };
  for (const auto& instr_name : registered_names)
  {
    // continue for ignored instructions
    if (std::find(ignore_list.begin(), ignore_list.end(), instr_name) != ignore_list.end())
    {
      continue;
    }
    // can create instruction
    auto inst = GlobalInstructionRegistry().Create(instr_name);
    EXPECT_TRUE(static_cast<bool>(inst));

    // Documentation object is as expected
    const auto doc = GlobalInstructionRegistry().GetDocumentation(instr_name);
    const auto doc_fields = doc.GetFieldNames();
    ASSERT_GE(doc_fields.size(), 2) << "Incorrect number of doc entries for instruction "
      << instr_name;
    EXPECT_NE(std::find(doc_fields.begin(), doc_fields.end(), Constants::INSTR_DOC_DESCRIPTION),
              doc_fields.end());
    EXPECT_NE(std::find(doc_fields.begin(), doc_fields.end(), Constants::INSTR_DOC_PLUGIN_NAME),
              doc_fields.end());
    EXPECT_EQ(doc.GetField(Constants::INSTR_DOC_PLUGIN_NAME), Constants::DOC_CORE_LIBRARY_NAME);
  }
}

TEST_F(InstructionRegistryTest, QueryRegistry)
{
  const auto& registry = GlobalInstructionRegistry();
  const auto registered_names = registry.RegisteredInstructionNames();

  // No plugins registered
  const auto plugin_names = GetAllPluginNames(registry);
  EXPECT_TRUE(plugin_names.empty());

  // Get all core instructions
  const auto core_instructions = GetInstructionsFromPlugin(registry,
                                                           Constants::DOC_CORE_LIBRARY_NAME);
  for (const auto& core_instr : core_instructions)
  {
    EXPECT_EQ(GetPluginForInstruction(registry, core_instr), Constants::DOC_CORE_LIBRARY_NAME);
  }
  // Get custom instructions that were directly registered (without plugin name)
  const auto custom_instructions = GetInstructionsFromPlugin(registry, "");
  const std::string empty{};
  for (const auto& custom_instr : custom_instructions)
  {
    EXPECT_EQ(GetPluginForInstruction(registry, custom_instr), empty);
  }
  // Since there are no plugins loaded, these two categories should add up to all registered
  // instructions
  EXPECT_EQ(core_instructions.size() + custom_instructions.size(), registered_names.size());
}

TEST_F(InstructionRegistryTest, CreateFailure)
{
  EXPECT_THROW(GlobalInstructionRegistry().Create("UndefinedInstructionName"),
               InvalidOperationException);
}

TEST_F(InstructionRegistryTest, InstructionDocs)
{
  InstructionRegistry registry{};
  // GetDocumentation throws for unknown instruction
  EXPECT_THROW(registry.GetDocumentation(TestInstruction::Type), InvalidOperationException);
  // Register test instruction and check documentation
  EXPECT_TRUE(RegisterInstruction<TestInstruction>(registry));
  auto doc = registry.GetDocumentation(TestInstruction::Type);
  EXPECT_EQ(doc.GetField(Constants::INSTR_DOC_DESCRIPTION), "TEST");
  // New field name does not exist yet
  const std::string field_name{"NewFieldName"};
  const std::string empty{};
  EXPECT_EQ(doc.GetField(field_name), empty);

  // Set new field in documentation
  const std::string field_val{"NewFieldValue"};
  registry.SetDocumentationField(TestInstruction::Type, field_name, field_val);
  doc = registry.GetDocumentation(TestInstruction::Type);
  EXPECT_EQ(doc.GetField(Constants::INSTR_DOC_DESCRIPTION), "TEST");
  EXPECT_EQ(doc.GetField(field_name), field_val);
}

TEST_F(InstructionRegistryTest, SetAllEmptyDocFields)
{
  InstructionRegistry registry{};
  // GetDocumentation throws for unknown instruction
  EXPECT_THROW(registry.GetDocumentation(TestInstruction::Type), InvalidOperationException);
  // Register test instruction and check documentation
  EXPECT_TRUE(RegisterInstruction<TestInstruction>(registry));
  auto doc = registry.GetDocumentation(TestInstruction::Type);
  EXPECT_EQ(doc.GetField(Constants::INSTR_DOC_DESCRIPTION), "TEST");
  // New field name does not exist yet
  const std::string field_name{"NewFieldName"};
  const std::string empty{};
  EXPECT_EQ(doc.GetField(field_name), empty);

  // Set new field in documentation
  const std::string field_val{"NewFieldValue"};
  SetAllEmptyDocFields(registry, field_name, field_val);
  doc = registry.GetDocumentation(TestInstruction::Type);
  EXPECT_EQ(doc.GetField(Constants::INSTR_DOC_DESCRIPTION), "TEST");
  EXPECT_EQ(doc.GetField(field_name), field_val);
  // Calling SetAllEmptyDocFields with another value but same field will have no effect, since
  // the field values are already non-empty
  const std::string field_val2{"YetAnotherFieldValue"};
  SetAllEmptyDocFields(registry, field_name, field_val2);
  doc = registry.GetDocumentation(TestInstruction::Type);
  EXPECT_EQ(doc.GetField(Constants::INSTR_DOC_DESCRIPTION), "TEST");
  EXPECT_EQ(doc.GetField(field_name), field_val);
}
