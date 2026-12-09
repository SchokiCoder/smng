/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026  Andy Frank Schoknecht
 */

#ifndef _SDB_H
#define _SDB_H

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>

/* Library info
 */

#define SDB_LIB_NAME      "SDB"
#define SDB_VERSION_MAJOR 0
#define SDB_VERSION_MINOR 0
#define SDB_VERSION_PATCH 1

/* Constant defines
 */

#ifdef _WIN32
#define SDB_DIR_DELIM '\\'
#else
#define SDB_DIR_DELIM '/'
#endif

#define SDB_DIR_MODE 0777

#define SDB_INDEX_FIRST      1
#define SDB_INDEX_FILENAME   "INDEX"
#define SDB_README_FILENAME  "README.txt"
#define SDB_VERSION_FILENAME "SDB_VERSION"

/* Configuration defines
 */

#ifndef SDB_BUF_SIZE
#define SDB_BUF_SIZE 64
#endif

#ifndef SDB_MAX_TABLES
#define SDB_MAX_TABLES 64
#endif

#ifndef SDB_PATH_SIZE
#define SDB_PATH_SIZE 1024
#endif

#ifndef SDB_TABLE_SIZE
#define SDB_TABLE_SIZE 32
#endif

#ifndef SDB_TABLENAME_SIZE
#define SDB_TABLENAME_SIZE 128
#endif

/* Macros
 */

/* Types
 */

typedef enum SDB_Datatype {
	SDB_DT_INT
} SDB_Datatype;

typedef enum SDB_Err {
	SDB_OK = 0,
	SDB_ECONVERSION,
	SDB_ECOULDNTCREATE,
	SDB_ECOULDNTOPEN,
	SDB_ECOULDNTWRITE,
	SDB_ENOTFOUND,
	SDB_ETOOLARGE,
	SDB_EVERSION
} SDB_Err;

union SDB_Data {
	int i;
};

struct SDB_Table {
	char name[SDB_TABLENAME_SIZE];

	size_t       fields;
	SDB_Datatype fieldt[SDB_TABLE_SIZE];
};

struct SDB {
	uint32_t v_major;
	uint32_t v_minor;
	uint32_t v_patch;

	char path[SDB_PATH_SIZE];

	size_t           tables;
	struct SDB_Table table[SDB_MAX_TABLES];
};

struct SDB_Dataset {
	const struct SDB_Table *tbl;
	union SDB_Data          data[SDB_TABLE_SIZE];
};

/* Constants
 */

const char *SDB_README_CONTENT = "# DISCLAIMER\n"
"\n"
"This directory, and its content have been created by %s, and " SDB_LIB_NAME ",\n"
"a minimal database engine.\n"
"See %s for more info.\n"
"\n"
"This directory and its files represent a database,\n"
"which aforementioned program needs to function.\n"
"You may browse and edit files within,\n"
"but you will be responsible for all the breakage you cause.\n"; 

const struct SDB_Table SDB_TABLE_VERSION = {
	.name = "",
	.fields = 3,
	.fieldt = {
		SDB_DT_INT,
		SDB_DT_INT,
		SDB_DT_INT,
	}
};

const struct SDB_Dataset SDB_DATASET_VERSION = {
	.tbl = &SDB_TABLE_VERSION,
	.data = {
		{SDB_VERSION_MAJOR},
		{SDB_VERSION_MINOR},
		{SDB_VERSION_PATCH},
	},
};

/* Function declarations
 */

SDB_Err
SDB_AddDataset(
	const struct SDB  *db,
	const char        *table,
	const char       **dataset);

SDB_Err
SDB_AddTable(
	struct SDB *db,
	const char *name);

SDB_Err
SDB_CatFilepath(
	char         *dest,
	const size_t  dest_size,
	const char   *src);

SDB_Err
SDB_CreateDb(
	struct SDB *db,
	const char *db_path,
	const char *app_name,
	const char *app_repo_url);

SDB_Err
SDB_MkDirParents(
	const char *path,
	mode_t      mode);

SDB_Err
SDB_New(
	struct SDB *db,
	const char *path);

SDB_Err
SDB_OpenDb(
	struct SDB *db,
	const char *path);

SDB_Err
SDB_ReadDataset(
	struct SDB         *db,
	struct SDB_Dataset *ds,
	const char         *filename,
	size_t             *fields_read);

SDB_Err
SDB_WriteDataset(
	const struct SDB         *db,
	const struct SDB_Dataset  ds,
	const char               *filename);

/* Function definitions
 */

#ifdef SDB_IMPL

SDB_Err
SDB_CatFilepath(
	char         *dest,
	const size_t  dest_size,
	const char   *src)
{
	size_t dest_len;
	size_t src_len;
	size_t pos;

	dest_len = strlen(dest);
	if (dest_len > 0 &&
	    dest[dest_len - 1] != SDB_DIR_DELIM) {
		if (dest_size <= dest_len + 1) {
			return SDB_ETOOLARGE;
		}
		dest[dest_len] = SDB_DIR_DELIM;
		dest_len++;
	}

	src_len = strlen(src);
	if (dest_size <= dest_len + src_len) {
		return SDB_ETOOLARGE;
	}

	if (dest_len > 0) {
		pos = dest_len;
	} else {
		pos = 0;
	}
	strncpy(&dest[pos], src, dest_size - pos);
	dest[dest_size - 1] = '\0';

	return SDB_OK;
}

SDB_Err
SDB_CreateDb(
	struct SDB *db,
	const char *db_path,
	const char *app_name,
	const char *app_repo_url)
{
	SDB_Err err;
	FILE *f;
	char path[SDB_PATH_SIZE] = "";

	err = SDB_New(db, db_path);
	if (SDB_OK != err) {
		return err;
	}

	err = SDB_MkDirParents(db_path, SDB_DIR_MODE);
	if (SDB_OK != err) {
		return err;
	}

	err = SDB_CatFilepath(path, SDB_PATH_SIZE, db_path);
	if (SDB_OK != err) {
		return err;
	}
	err = SDB_CatFilepath(path, SDB_PATH_SIZE, SDB_README_FILENAME);
	if (SDB_OK != err) {
		return err;
	}

	f = fopen(path, "w");
	if (NULL == f) {
		return SDB_ECOULDNTOPEN;
	}
	errno = 0;
	fprintf(f, SDB_README_CONTENT, app_name, app_repo_url);
	if (errno) {
		fclose(f);
		return SDB_ECOULDNTWRITE;
	}
	fclose(f);

	err = SDB_WriteDataset(db, SDB_DATASET_VERSION, SDB_VERSION_FILENAME);
	if (SDB_OK != err) {
		return err;
	}

	db->v_major = SDB_VERSION_MAJOR;
	db->v_minor = SDB_VERSION_MINOR;
	db->v_patch = SDB_VERSION_PATCH;

	return SDB_OK;
}

SDB_Err
SDB_MkDirParents(
	const char *path,
	mode_t      mode)
{
	const char dir_delim_str[2] = {SDB_DIR_DELIM, '\0'};

	char   buf[SDB_PATH_SIZE] = "";
	char  *delim;
	size_t path_len;

	path_len = strlen(path);
	if (path_len >= SDB_PATH_SIZE) {
		return SDB_ETOOLARGE;
	}
	strcpy(buf, path);
	buf[path_len] = '\0';
	delim = buf;

	while (1) {
		if (SDB_DIR_DELIM == *delim) {
			delim += 1;
		}

		delim = strstr(delim, dir_delim_str);
		if (NULL != delim) {
			*delim = '\0';
		}

		errno = 0;
		if (mkdir(path, mode) != 0 &&
		    errno != EEXIST) {
			return SDB_ECOULDNTCREATE;
		}

		if (NULL != delim) {
			*delim = SDB_DIR_DELIM;
		} else {
			break;
		}
	}

	return SDB_OK;
}

SDB_Err
SDB_New(
	struct SDB *db,
	const char *path)
{
	size_t path_len;

	memset(db, 0, sizeof(*db));

	path_len = strlen(path);
	if (path_len >= SDB_PATH_SIZE) {
		return SDB_ETOOLARGE;
	}
	strcpy(db->path, path);
	db->path[path_len] = '\0';

	return SDB_OK;
}

SDB_Err
SDB_OpenDb(
	struct SDB *db,
	const char *path)
{
	SDB_Err            err;
	struct SDB_Dataset v = {
		.tbl = &SDB_TABLE_VERSION,
	};
	size_t             read;

	err = SDB_New(db, path);
	if (SDB_OK != err) {
		return err;
	}

	err = SDB_ReadDataset(db, &v, SDB_VERSION_FILENAME, &read);
	if (SDB_OK != err) {
		return err;
	}

	db->v_major = v.data[0].i;
	db->v_minor = v.data[1].i;
	db->v_patch = v.data[2].i;

	if (SDB_VERSION_MAJOR < db->v_major) {
		return SDB_EVERSION;
	}

	/* TODO look for tables */
	db->tables = 0;

	return SDB_OK;
}

SDB_Err
SDB_ReadDataset(
	struct SDB         *db,
	struct SDB_Dataset *ds,
	const char         *filename,
	size_t             *fields_read)
{
	char     buf[SDB_BUF_SIZE];
	SDB_Err  err;
	FILE    *f;
	size_t   i;
	char     path[SDB_PATH_SIZE];

	if (NULL != fields_read) {
		*fields_read = 0;
	}

	err = SDB_CatFilepath(path, SDB_PATH_SIZE, db->path);
	if (SDB_OK != err) {
		return err;
	}
	err = SDB_CatFilepath(path, SDB_PATH_SIZE, ds->tbl->name);
	if (SDB_OK != err) {
		return err;
	}
	err = SDB_CatFilepath(path, SDB_PATH_SIZE, filename);
	if (SDB_OK != err) {
		return err;
	}

	f = fopen(path, "r");
	if (NULL == f) {
		return SDB_ENOTFOUND;
	}

	for (i = 0; i < ds->tbl->fields; i++) {
		if (fgets(buf, SDB_BUF_SIZE, f) == NULL) {
			break;
		}

		switch (ds->tbl->fieldt[i]) {
		case SDB_DT_INT:
			errno = 0;
			ds->data[i].i = strtol(buf, NULL, 10);
			if (errno) {
				return SDB_ECONVERSION;
			}
			break;
		}
	}

	if (NULL != fields_read) {
		*fields_read = i;
	}

	fclose(f);

	return SDB_OK;
}

SDB_Err
SDB_WriteDataset(
	const struct SDB         *db,
	const struct SDB_Dataset  ds,
	const char               *filename)
{
	SDB_Err  err;
	FILE    *f;
	size_t   i;
	char     path[SDB_PATH_SIZE];

	err = SDB_CatFilepath(path, SDB_PATH_SIZE, db->path);
	if (SDB_OK != err) {
		return err;
	}
	err = SDB_CatFilepath(path, SDB_PATH_SIZE, ds.tbl->name);
	if (SDB_OK != err) {
		return err;
	}
	err = SDB_CatFilepath(path, SDB_PATH_SIZE, filename);
	if (SDB_OK != err) {
		return err;
	}

	f = fopen(path, "w");
	if (NULL == f) {
		return SDB_ECOULDNTOPEN;
	}

	for (i = 0; i < ds.tbl->fields; i++) {
		errno = 0;
		switch (ds.tbl->fieldt[i]) {
		case SDB_DT_INT:
			fprintf(f, "%i\n", ds.data[i].i);
			if (errno) {
				return SDB_ECOULDNTWRITE;
			}
			break;
		}
	}

	fclose(f);

	return SDB_OK;
}

#endif /* SDB_IMPL */

#endif /* _SDB_H */
