# Basis

The very basis is to assume a suckless / Linux / K&R code style guide.
Naming is mostly derived from Go.

# Naming

Snake case is restricted to defines, consts and when separating from namespace.
Otherwise camel case is to be used.
Namespaces should preferably be all uppercase, types should begin upper case,
and the rest should begin with lower case.

- Const: `const int MAX_PLAYER_HEALTH = 100;`
- Defines: `#define TABLE_SIZE 20`
- Functions: `saveWorld`
- Namespaces: `SDB_someFunc`
- Types: `struct WorldFile {`
- Variables: `int playerHealth;`

# File names

Prefer all lowercase and snake case.

# Indentation

Indent with tabs.
Set tab length to 8 in your editor.

```
void
handleWorldResize(struct World w)
{
	doSomething();

	if (w.width > w.height) {
		w.width = w.height;
	}
}
```

# Function declaration

The return type gets its own line.
Parameters always get their own increased tab indentation level.
They are not next to the function name, unless there is only one parameter.

```
void
WorldTick(struct World *w);
```

Right:
```
int
SDB_CreateDb(
	struct SDB *db,
	const char *db_path)
{
	...
}
```

Wrong:
```
int
SDB_CreateDb(struct SDB *db,
             const char *db_path)
{
	...
}
```

# 80 col line length

Break up long function calls, adding a level, with all parameters on that level.
When is it too long 80 columns, based on a tab being equivalent to 8 spaces.

```
	funcWithManyArgs(
		active,
		buf,
		bufLen,
		database,
		player,
		renderer,
		screen,
		world);
```

Breaking up ifs doesn't warrant a tab level.
Why? Because `if (` can never change in length, unlike function names.
Breaking up ifs is encouraged even when everything would fit in one line.
Why? Because it's a nice list.

```
	if (boolA == true &&
	    boolB == false) {
		printf("YIPPIE\n");
	}
```

# Switch and case

`switch` and `case` shall live on the same level.
If the switch is on a in-house enum, avoid `default` if possible.
Why? Because once the enum gets new members,
the compiler warns about these not being handled in every relevant switch,
making it almost impossible to forget updating them.

# If

Keep assignments out of if checks. Instead split it up.
Prefer yoda syntax whenever possible.
Avoid operator-less if checks.

Right:
```
	*ent = WorldGetEntityId(wld, x, y);
	if (1 == *ent) {
		...
	}
```

Wrong:
```
	*ent = WorldGetEntityId(wld, x, y);
	if (*ent == 1) {
		...
	}
```
Because accidentally typing `if (*ent = 1) {` compiles without warning.

Wrong:
```
	if (*ent = WorldGetEntityId(wld, x, y)) {
		...
	}
```
Because type changes after the fact can change predicted behavior.
More on that in a second.

Wrong:
```
	*ent = WorldGetEntityId(wld, x, y);
	if (*ent) {
		...
	}
```
If `ent` ever gets changed from `int *ent` to `int **ent`,
this if will continue to be compiled without warning.

# Splitting the code into multiple files

If your main.c gets too large or you have other reasons to split,
please prefer the header only approach,
and guard the implementations with an according with an `APPNAME_IMPL` macro.

# Underlining the basis

If you read the original documents instead, which I'll link below,
you can skip this chapter.

<https://suckless.org/coding_style/>
<https://www.kernel.org/doc/Documentation/process/coding-style.rst>

Otherwise have a summary of the most important things.

## suckless

Put variable declarations at the start of the function,
rather than littering them throughout it.
Comment cases that fall through:
```
	switch (letter) {
	case 'a': /* FALLTHROUGH */
	case 'A':
		doSome();
		break;
	}
```

# UNDERMINING the basis

## suckless

Use stdbool.h if you want, because why not?
Again, never mix assignments with if checks.
