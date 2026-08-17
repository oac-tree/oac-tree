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

#include <sup/oac-tree/generic_utils.h>

#include <gtest/gtest.h>

#include <sys/stat.h>

#include <cstdio>

using namespace sup::oac_tree;

const std::string TEST_FILE_NAME = "GenericUtilsTestFile";

class GenericUtilsTest : public ::testing::Test
{
protected:
  GenericUtilsTest();
  virtual ~GenericUtilsTest();

  sup::UnitTestHelper::TemporaryTestFile m_test_file;
};

TEST_F(GenericUtilsTest, FileExists)
{
  EXPECT_TRUE(utils::FileExists(TEST_FILE_NAME));
  EXPECT_FALSE(utils::FileExists("DoesNotExist"));
}

TEST_F(GenericUtilsTest, GetEnvironmentVariable)
{
  auto env_var = utils::GetEnvironmentVariable("PATH");
  EXPECT_FALSE(env_var.empty());
  env_var = utils::GetEnvironmentVariable("THIS_ENVIRONMENT_VARIABLE_DOES_NOT_EXIST");
  EXPECT_TRUE(env_var.empty());
}

// CreateDir rejects an empty pathname.
TEST_F(GenericUtilsTest, CreateDirEmptyPathFails)
{
  EXPECT_FALSE(utils::CreateDir(""));
}

// CreateDir creates a new directory, including missing parent directories.
TEST_F(GenericUtilsTest, CreateDirCreatesNestedDirectories)
{
  const std::string base = "GenericUtilsTestDir";
  const std::string nested = base + "/child/grandchild";

  EXPECT_TRUE(utils::CreateDir(nested));

  struct stat info{};
  ASSERT_EQ(::stat(nested.c_str(), &info), 0);
  EXPECT_TRUE(S_ISDIR(info.st_mode));

  // Clean up bottom-up.
  ::rmdir(nested.c_str());
  ::rmdir((base + "/child").c_str());
  ::rmdir(base.c_str());
}

// CreateDir returns true when the directory already exists.
TEST_F(GenericUtilsTest, CreateDirExistingDirectorySucceeds)
{
  const std::string dir = "GenericUtilsTestExisting";

  ASSERT_TRUE(utils::CreateDir(dir));
  EXPECT_TRUE(utils::CreateDir(dir));

  ::rmdir(dir.c_str());
}

// CreateDir fails when a path component is an existing file rather than a directory.
TEST_F(GenericUtilsTest, CreateDirFailsWhenParentIsFile)
{
  EXPECT_FALSE(utils::CreateDir(TEST_FILE_NAME + "/sub"));
}

GenericUtilsTest::GenericUtilsTest()
    : m_test_file(TEST_FILE_NAME, "test")
{}

GenericUtilsTest::~GenericUtilsTest() = default;
