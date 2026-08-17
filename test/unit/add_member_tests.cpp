/******************************************************************************
 * $HeadURL: $
 * $Id: $
 *
 * Project       : SUP oac-tree
 *
 * Description   : Unit test code
 *
 * Author        : Carlos Miguel Silva (EXT)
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
#include <sup/oac-tree/exceptions.h>
#include <sup/oac-tree/execution_status.h>
#include <sup/oac-tree/instruction_registry.h>
#include <sup/oac-tree/sequence_parser.h>

using namespace sup::oac_tree;

class AddMemberTest : public ::testing::Test
{
};

TEST_F(AddMemberTest, Setup)
{
  Procedure proc;
  auto instr = GlobalInstructionRegistry().Create("AddMember");
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);

  EXPECT_TRUE(instr->AddAttribute("inputVar", "input_var"));
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);
  EXPECT_TRUE(instr->AddAttribute("outputVar", "output_var"));
  EXPECT_THROW(instr->Setup(proc), InstructionSetupException);
  EXPECT_TRUE(instr->AddAttribute("memberName", "var_name"));
  EXPECT_NO_THROW(instr->Setup(proc));
}

TEST_F(AddMemberTest, AddedUint8Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint8"}'
               value='125'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedInt8Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"int8"}'
               value='-100'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedUint16Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint16"}'
               value='125'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedInt16Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"int8"}'
               value='-100'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedUint32Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedInt32Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"int32"}'
               value='-1234'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedUint64Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint64"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedInt64Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"int64"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedFloat32Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"float32"}'
               value='12.3'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedFloat64Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"float64"}'
               value='12.3'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedChar8Successfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"char8"}'
               value='12'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedBoolSuccessfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"bool"}'
               value='0'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"value":{"type":"uint64"}}]}'
               value='{"value":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedUint32ToArraySuccessfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
        <Equals leftVar="var1" rightVar="var2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"array","attributes":[{"val1": {"type":"uint32"}}]}'
               value='{"val1":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedToMultiLevelStructSuccessfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2.val2"/>
        <Equals leftVar="var1" rightVar="var2.val2.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"bool"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type": "struct","attributes": [{"val1": {"type": "uint64"}},{"val2": {"type": "struct","attributes": [{"val22": {"type": "uint64"}}]}}]}'
               value='{"val2":{"val22":1256},"val1":1729}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, AddedFromAndToMultiLevelStructSuccessfully)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1.pars" memberName="a" outputVar="var2.system.params"/>
        <Equals leftVar="var1.pars" rightVar="var2.system.params.a"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type": "struct","attributes": [{"pars": {"type": "uint64"}},{"val2": {"type": "struct","attributes": [{"val22": {"type": "uint64"}}]}}]}'
               value='{"val2":{"val22":1256},"pars":1729}'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type": "struct","attributes": [{"val1": {"type": "uint64"}},{"system": {"type": "struct","attributes": [{"params": {"type": "struct","attributes": [{"val22": {"type": "uint64"}}]}}]}}]}'
               value='{"system":{"params":{"val22":1256}},"val1":1729}'/>/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_TRUE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, FailMissingVariable)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var" memberName="a" outputVar="var2"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"a":{"type":"uint64"}}]}'
               value='{"a":12345}'/>' />
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, FailVariableNonStruct)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               type='{"type":"uint32"}'
               value='42'/>' />
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, FailEmptyMemberName)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var" memberName="" outputVar="var2"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"a":{"type":"uint64"}}]}'
               value='{"a":12345}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, FailInvalidMemberName)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var" memberName="invalid.name" outputVar="var2"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"a":{"type":"uint64"}}]}'
               value='{"a":12345}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, FailMemberAlreadyExists)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"a":{"type":"uint64"}}]}'
               value='{"a":12345}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, FailTypeLockedDynamicTypeExplicitlyDefined)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="false"
               type='{"type":"struct","attributes":[{"b":{"type":"uint64"}}]}'
               value='{"b":12345}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, FailTypeLockedDynamicTypeImplicitlyDefined)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               type='{"type":"struct","attributes":[{"b":{"type":"uint64"}}]}'
               value='{"b":12345}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

TEST_F(AddMemberTest, FailAddToStructInArrayOfStructs)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="var2[0]"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
            dynamicType="true"
            type='{"type":"array","multiplicity":2,"element":{"type":"struct","attributes":[{"field0":{"type":"uint64"}},{"field1":{"type":"uint64"}}]}}'
            value='[{"field0":3,"field1":4},{"field0":5,"field1":6}]'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

// Execution fails when the output variable is not present in the workspace.
TEST_F(AddMemberTest, FailOutputVariableNotFound)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="a" outputVar="missing"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}

// Execution fails on an empty member name once both variables are resolved.
TEST_F(AddMemberTest, FailEmptyMemberNameWithValidVariables)
{
  const std::string body{
      R"(
    <Sequence>
        <AddMember inputVar="var1" memberName="" outputVar="var2"/>
    </Sequence>
    <Workspace>
        <Local name="var1"
               type='{"type":"uint32"}'
               value='12345'/>
        <Local name="var2"
               dynamicType="true"
               type='{"type":"struct","attributes":[{"a":{"type":"uint64"}}]}'
               value='{"a":12345}'/>
    </Workspace>
)"};

  sup::UnitTestHelper::EmptyUserInterface ui;
  auto proc = ParseProcedureString(sup::UnitTestHelper::CreateProcedureString(body));

  ASSERT_TRUE(proc.get() != nullptr);
  EXPECT_FALSE(sup::UnitTestHelper::TryAndExecute(proc, ui));
}
