/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026  Andy Frank Schoknecht
 */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define SDB_IMPL
#include "SDB.h"

#define TABLENAME "addtbltest"

void
testCreate(char *dbPath)
{
	struct SDB db;

	assert(SDB_CreateDb(&db, dbPath, "SDB_test", APP_REPOSITORY) == SDB_OK);
	assert(SDB_VERSION_MAJOR == db.vMajor);
	assert(SDB_VERSION_MINOR == db.vMinor);
	assert(SDB_VERSION_PATCH == db.vPatch);
	assert(strcmp(db.path, dbPath) == 0);
	assert(db.tables == 0);

	assert(SDB_CreateDb(
		&db,
		"/usr/share/thisshouldntbehere",
		"SDB_test",
		APP_REPOSITORY) ==
			SDB_ECOULDNTCREATE);
	assert(db.vMajor == 0);
	assert(db.vMinor == 0);
	assert(db.vPatch == 0);
	assert(db.tables == 0);
}

void
testOpen(const char *dbPath)
{
	struct SDB db;

	assert(SDB_OpenDb(&db, dbPath) == SDB_OK);
	assert(SDB_VERSION_MAJOR == db.vMajor);
	assert(SDB_VERSION_MINOR == db.vMinor);
	assert(SDB_VERSION_PATCH == db.vPatch);
	assert(strcmp(db.path, dbPath) == 0);
	assert(db.tables == 0);

	assert(SDB_OpenDb(&db, "/usr/share/thisshouldntbehere") ==
		SDB_ENOTFOUND);
	assert(db.vMajor == 0);
	assert(db.vMinor == 0);
	assert(db.vPatch == 0);
	assert(db.tables == 0);
}
/*
void
testAddTable(const char *dbPath)
{
	struct SDB db;

	SDB_OpenDb(&db, dbPath);
	assert(db.tables == 0);

	assert(SDB_AddTable(&db, TABLENAME) == SDB_OK);
	assert(db.tables == 1);

	assert(SDB_AddTable(&db, TABLENAME) == SDB_ERR_ALREADYEXISTS);
	assert(db.tables == 1);
}

testAddDataset(const char *dbPath)
{
	const char **data = {
		"this",
		"is",
		"a",
		"test",
		"",
		"also an empty line and a line with spaces",
		"shouldn't be an issue",
	};
	struct SDB db;

	SDB_OpenDb(&db, dbPath);
	assert(db.tables == 1);
	assert(SDB_GetTableIndex(&db, TABLENAME) == SDB_INDEX_FIRST);

	assert(SDB_AddDataset(&db, TABLENAME, data) == SDB_OK);
	assert(SDB_GetTableIndex(&db, TABLENAME) == SDB_INDEX_FIRST + 1);
}
*/
int
main(
	int    argc,
	char **argv)
{
	char dbPath[SDB_PATH_SIZE] = "";
	char *home;

	(void) argc;
	(void) argv;

	home = getenv("HOME");
	assert(NULL != home);

	assert(SDB_CatFilepath(dbPath, SDB_PATH_SIZE, home) == SDB_OK);
	assert(SDB_CatFilepath(
		dbPath,
		SDB_PATH_SIZE,
		".local/share/SDB_test") == SDB_OK);

	testCreate(dbPath);
	testOpen(dbPath);
	/*testAddTable(dbPath);
	testAddDataset(dbPath);*/

	printf("All tests passed :)\n");

	return 0;
}
