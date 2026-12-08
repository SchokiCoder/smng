/*
	SchokiManager
	Copyright (C) 2021	Andy Frank Schoknecht

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef TOOLS_H
#define TOOLS_H

#include <stdbool.h>
#include <time.h>

#include "config.h"

typedef struct sqlite3 sqlite3;
typedef enum Command Command;

void print_cmd_help( const Command cmd );

int database_connect( sqlite3 **db );

int is_prev_record_done( sqlite3 *db, int *record_id, bool *record_done );

int show_records( sqlite3 *db, const time_t begin, const time_t end );

int parse_id( sqlite3 *db, const int raw, const bool is_project, int *result );

#ifdef SANITIZE_DATETIME
int sanitize_datetime(
	const int year, const int month, const int day,
	const int hour, const int minute );
#endif

#endif /* TOOLS_H */
