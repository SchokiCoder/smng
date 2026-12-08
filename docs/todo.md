# smng 3.0.0

- [x] burn away the techs, begin again
The license has been changed to MPL-2.0, the copyright updated.
Rust is GOne. SQL will be left behind.
Let's try to reach ultimate simplicity. No dependencies.

- [x] add help command
- [x] add basic database creation

- [x] ~add JSON config?~
~This would replace a hardwired config.go~
No, just save config values in the DB in its own table.
Without this, this project should qualify for a suckless tag.

- [x] add SDB, a lib to make things even simpler
- [x] SDB: fix `SDB_CatFilepath`
- [x] SDB: fix `SDB_MkDirParents`
- [ ] SDB: implement `SDB_OpenDb`
- [ ] SDB: implement `SDB_AddDataset`
- [ ] SDB: implement `SDB_AddTable`
- [ ] SDB: test `testCreate` should fail when DB already there
- [ ] SDB: add foreign keys
- [ ] SDB: add `AddUniqueDataset`

- [ ] add add-project command
- [ ] add list-projects command
- [ ] add set-project-name command
- [ ] add archive-project command ?
- [ ] add delete-project command
- [ ] add start command
- [ ] add status command
- [ ] add stop command
- [ ] add add-entry command
- [ ] add set-entry-project command
- [ ] add set-entry-description command
- [ ] add set-entry-begin command
- [ ] add set-entry-end command
- [ ] add delete-entry command
- [ ] add transfer-project-entries command
- [ ] add swap-project-entries command
- [ ] add show-week command
- [ ] add show-month command
- [ ] add show-project command
- [ ] add check-db command
- [ ] add show-db command
- [ ] add transfer-db command

- [ ] add min and max work time per week
- [ ] and a warning/alarming method for when min/max work time is not met
For min have a daily quota. You need to achieve (100/7) % every day.
When you start up machine,
and you have under (100 / 7 * weekday) % print warning once. 
This needs a cronjob or a daemon? Rather a cronjob.
For max, notify as soon as the time is met. Easy.

- [ ] BSDs compatiblity
- [ ] Windows compatiblity?

- [ ] rewrite README.md

- [ ] git tag to release
