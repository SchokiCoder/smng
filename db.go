// SPDX-License-Identifier: MPL-2.0
// Copyright (C) 2021 - 2023, 2026  Andy Frank Schoknecht

package main

import (
	"fmt"
	"os"
	"path"
)

const (
	dbFileIndex = "INDEX"
	dbFileReadme = "README.txt"
	dbFileVersion = "VERSION"
	dbTableEntries = "entries"
	dbTableProjects = "projects"

	permDir = 0777
	permFile = 0666
)

const dbContentIndex = `1
`

const dbContentfReadme = `This directory, including its content have been created by %v,
a personal work time manager.
See %v for more info.

This directory and its files represent a database,
which said program needs to function.
You may browse and edit files within,
but you will be responsible for all the breakage you cause. 
`

func dbCreate(
) bool {
	var (
		dbContentReadme []byte
		dbPath          string
		dbPathEntries   string
		dbPathProjects  string
		ok              bool
	)

	dbPath, ok = dbGetPath()
	if !ok {
		return false
	}

	dbContentReadme = []byte(fmt.Sprintf(
		dbContentfReadme,
		AppNameFormal,
		AppRepository))
	if !dbCreateFile(dbPath, dbFileReadme, dbContentReadme) {
		return false
	}
	if !dbCreateFile(dbPath, dbFileVersion, []byte(AppVersion)) {
		return false
	}

	dbPathEntries = path.Join(dbPath, dbTableEntries)
	if !dbCreateDir(dbPathEntries) {
		return false
	}
	if !dbCreateFile(dbPathEntries, dbFileIndex, []byte(dbContentIndex)) {
		return false
	}

	dbPathProjects = path.Join(dbPath, dbTableProjects)
	if !dbCreateDir(dbPathProjects) {
		return false
	}
	if !dbCreateFile(dbPathProjects, dbFileIndex, []byte(dbContentIndex)) {
		return false
	}

	return true
}

func dbCreateDir(
	path string,
) bool {
	if os.MkdirAll(path, permDir) != nil {
		fmt.Printf("Database path \"%v\" cannot be created\n", path)
		return false
	}

	return true
}

func dbCreateFile(
	filepath string,
	file     string,
	content  []byte,
) bool {
	if !path.IsAbs(filepath) {
		fmt.Printf("Relative path given \"%v\"\n", filepath)
		return false
	}

	err := os.WriteFile(path.Join(filepath, file), content, permFile)
	if err != nil {
		fmt.Printf("Cannot write DB file \"%v\"\n", file)
		return false
	}

	return true
}

func dbGetPath(
) (string, bool) {
	var (
		home string
		ret  string
	)

	home, err := os.UserHomeDir()
	if err != nil {
		fmt.Printf("Could not get user home directory\n")
		return "", false
	}

	ret = path.Join(home, ".local", "share", AppName)
	if !dbCreateDir(ret) {
		return "", false
	}

	return ret, true
}
