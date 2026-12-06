// SPDX-License-Identifier: MPL-2.0
// Copyright (C) 2021 - 2023, 2026  Andy Frank Schoknecht

package main

import (
	"fmt"
	"os"
)

var (
	AppLicense    string
	AppLicenseUrl string
	AppName       string
	AppNameFormal string
	AppRepository string
	AppVersion    string
)

const (
	cmdAboutShort =                  "a"
	cmdAbout =                       "about"
	cmdAddEntry =                    "add-entry"
	cmdAddProject =                  "add-project"
	cmdAddEntryShort =               "ae"
	cmdAddProjectShort =             "apr"
	cmdArchiveProject =              "archive-project"
	cmdCheckDbShort =                "chdb"
	cmdCheckDb =                     "check-db"
	cmdDeleteEntryShort =            "dele"
	cmdDeleteProjectShort =          "delp"
	cmdDeleteEntry =                 "delete-entry"
	cmdDeleteProject =               "delete-project"
	cmdHelpShort =                   "h"
	cmdHelp =                        "help"
	cmdListProjects =                "list-projects"
	cmdListProjectsShort =           "lpr"
	cmdSetEntryBeginShort =          "seb"
	cmdSetEntryDescriptionShort =    "sed"
	cmdSetEntryEndShort =            "see"
	cmdSetEntryProjectShort =        "sep"
	cmdSetEntryBegin =               "set-entry-begin"
	cmdSetEntryDescription =         "set-entry-description"
	cmdSetEntryEnd =                 "set-entry-end"
	cmdSetEntryProject =             "set-entry-project"
	cmdSetProjectName =              "set-project-name"
	cmdShowDbShort =                 "shdb"
	cmdShowMonthShort =              "shm"
	cmdShowDb =                      "show-db"
	cmdShowMonth =                   "show-month"
	cmdShowProject =                 "show-project"
	cmdShowWeek =                    "show-week"
	cmdShowProjectShort =            "shp"
	cmdShowWeekShort =               "shw"
	cmdStopShort =                   "sp"
	cmdSwapProjectEntriesShort =     "spe"
	cmdSetProjectNameShort =         "spn"
	cmdStatusShort =                 "ss"
	cmdStartShort =                  "st"
	cmdStart =                       "start"
	cmdStatus =                      "status"
	cmdStop =                        "stop"
	cmdSwapProjectEntries =          "swap-project-entries"
	cmdTransferProjectEntriesShort = "tpe"
	cmdTransferDb =                  "transfer-db"
	cmdTransferProjectEntries =      "transfer-project-entries"
	cmdTransferDbShort =             "trdb"

	tblEntries = "entries"
	tblProjects = "projects"
)

const (
	flagDeleteProjectPurge = "-purge"
)

const appAbout = `The source code of "%v" aka %v %v is available,
licensed under the %v at:
%v

If you did not receive a copy of the license, see below:
%v
`

const appHelp = `Usage %v COMMAND [OPTIONS]

Info commands:

    %v %v
        Prints application info.

    %v %v
        Prints this text.

Project commands:

    %v %v PROJECT_NAME
        Adds a new project.

    %v %v
        Lists all projects.

    %v %v PROJECT_NAME NEW_PROJECT_NAME
        Sets the project name to the new one.

    %v PROJECT_NAME
        Archives or unarchives a project.

    %v %v [%v] PROJECT_NAME
        Deletes a project.
        If given with the %v flag,
        will also delete all associated work time entries.

Record commands:

    %v %v PROJECT_NAME
        Starts a work time entry with given project name.

    %v %v
        Shows current work status.

    %v %v DESCRIPTION
        Stops a work time entry with given description.

    %v %v PROJECT_NAME DESCRIPTION BEGIN_YEAR BEGIN_MONTH BEGIN_DAY BEGIN_HOUR BEGIN_MINUTE [END_YEAR END_MONTH END_DAY END_HOUR END_MINUTE]
        Adds a complete entry.
        If no end time is given, current time will be used for it.

    %v %v ENTRY_ID PROJECT_NAME
        Sets the project of the given entry.

    %v %v ENTRY_ID DESCRIPTION
        Sets the description of the given entry.

    %v %v ENTRY_ID YEAR MONTH DAY HOUR MINUTE
        Sets the begin of the given entry.

    %v %v ENTRY_ID YEAR MONTH DAY HOUR MINUTE
        Sets the end of the given entry.

    %v %v ENTRY_ID
        Deletes a given entry.

    %v %v SOURCE_PROJECT_NAME DESTINATION_PROJECT_NAME
        Transfers all entries from one project to another.

    %v %v PROJECT_NAME_A PROJECT_NAME_B
        Swaps all entries between two projects.

Report commands:

    %v %v [YEAR MONTH DAY]
        Shows entries of a week from given date.
        If no date is given, current week is being shown.

    %v %v [YEAR MONTH]
        Shows entries of a given month.
        If no month is given, current month is being shown.

    %v %v PROJECT_NAME
        Shows entries of a given project.

Admin commands:

    %v %v
        Checks health of a database, and prints any problems.

    %v %v
        Shows filepath to database.

    %v %v SOURCE_DATABASE_PATH DESTINATION_DATABASE_PATH
        Transfers projects and entries of one database to another.
`

func checkCmdArgs(
	minArgs uint,
	maxArgs uint,
	cmd string,
	cmdArgs []string,
) bool {
	if len(cmdArgs) < 1 {
		fmt.Printf(
			"Too few arguments given for command \"%v\"\n",
			cmd)
		return false
	} else if len(cmdArgs) > 1 {
		fmt.Printf(
			"Too many arguments given for command \"%v\"\n",
			cmd)
		return false
	}

	return true
}

func help(
) {
	fmt.Printf(
		appHelp,
		os.Args[0],
		cmdAboutShort, cmdAbout,
		cmdHelpShort, cmdHelp,
		cmdAddProjectShort, cmdAddProject,
		cmdListProjectsShort, cmdListProjects,
		cmdSetProjectNameShort, cmdSetProjectName,
		cmdArchiveProject,
		cmdDeleteProjectShort, cmdDeleteProject,
		flagDeleteProjectPurge, flagDeleteProjectPurge,
		cmdStartShort, cmdStart,
		cmdStatusShort, cmdStatus,
		cmdStopShort, cmdStop,
		cmdAddEntryShort, cmdAddEntry,
		cmdSetEntryProjectShort, cmdSetEntryProject,
		cmdSetEntryDescriptionShort, cmdSetEntryDescription,
		cmdSetEntryBeginShort, cmdSetEntryBegin,
		cmdSetEntryEndShort, cmdSetEntryEnd,
		cmdDeleteEntryShort, cmdDeleteEntry,
		cmdTransferProjectEntriesShort, cmdTransferProjectEntries,
		cmdSwapProjectEntriesShort, cmdSwapProjectEntries,
		cmdShowWeekShort, cmdShowWeek,
		cmdShowMonthShort, cmdShowMonth,
		cmdShowProjectShort, cmdShowProject,
		cmdCheckDbShort, cmdCheckDb,
		cmdShowDbShort, cmdShowDb,
		cmdTransferDbShort, cmdTransferDb)
}

func main(
) {
	var (
		cmd string
		cmdArgs []string
	)

	if len(os.Args) < 2 {
		fmt.Printf("No command given\n\n")
		help()
		return
	}

	cmd = os.Args[1]
	cmdArgs = os.Args[2:]

	switch (cmd) {
	case cmdAboutShort: fallthrough
	case cmdAbout:
		fmt.Printf(
			appAbout,
			AppNameFormal,
			AppName,
			AppVersion,
			AppLicense,
			AppRepository,
			AppLicenseUrl)

	case cmdAddProjectShort: fallthrough
	case cmdAddProject:
		checkCmdArgs(1, 1, cmd, cmdArgs)
		dbAddSet(tblProjects, cmdArgs[0])

	default:
		fmt.Printf("Unknown command \"%v\"\n\n", cmd)
		fallthrough
	case cmdHelpShort: fallthrough
	case cmdHelp:
		help()
	}
}
