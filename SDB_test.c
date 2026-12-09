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
testCreate(char *db_path)
{
	struct SDB db;

	assert(SDB_CreateDb(&db, db_path, "SDB_test", APP_REPOSITORY) == SDB_OK);
	assert(SDB_VERSION_MAJOR == db.v_major);
	assert(SDB_VERSION_MINOR == db.v_minor);
	assert(SDB_VERSION_PATCH == db.v_patch);
	assert(strcmp(db.path, db_path) == 0);
	assert(db.tables == 0);

	assert(SDB_CreateDb(
		&db,
		"/usr/share/thisshouldntbehere",
		"SDB_test",
		APP_REPOSITORY) ==
			SDB_ECOULDNTCREATE);
	assert(db.v_major == 0);
	assert(db.v_minor == 0);
	assert(db.v_patch == 0);
	assert(db.tables == 0);
}

void
testOpen(const char *db_path)
{
	struct SDB db;

	assert(SDB_OpenDb(&db, db_path) == SDB_OK);
	assert(SDB_VERSION_MAJOR == db.v_major);
	assert(SDB_VERSION_MINOR == db.v_minor);
	assert(SDB_VERSION_PATCH == db.v_patch);
	assert(strcmp(db.path, db_path) == 0);
	assert(db.tables == 0);

	assert(SDB_OpenDb(&db, "/usr/share/thisshouldntbehere") ==
		SDB_ENOTFOUND);
	assert(db.v_major == 0);
	assert(db.v_minor == 0);
	assert(db.v_patch == 0);
	assert(db.tables == 0);
}
/*
void
testAddTable(const char *db_path)
{
	struct SDB db;

	SDB_OpenDb(&db, db_path);
	assert(db.tables == 0);

	assert(SDB_AddTable(&db, TABLENAME) == SDB_OK);
	assert(db.tables == 1);

	assert(SDB_AddTable(&db, TABLENAME) == SDB_ERR_ALREADYEXISTS);
	assert(db.tables == 1);
}

testAddDataset(const char *db_path)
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

	SDB_OpenDb(&db, db_path);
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
	char db_path[SDB_PATH_SIZE] = "";
	char *home;

	(void) argc;
	(void) argv;

	home = getenv("HOME");
	assert(NULL != home);

	assert(SDB_CatFilepath(db_path, SDB_PATH_SIZE, home) == SDB_OK);
	assert(SDB_CatFilepath(
		db_path,
		SDB_PATH_SIZE,
		".local/share/SDB_test") == SDB_OK);

	testCreate(db_path);
	testOpen(db_path);
	/*testAddTable(db_path);
	testAddDataset(db_path);*/

	printf("All tests passed :)\n");

	return 0;
}
