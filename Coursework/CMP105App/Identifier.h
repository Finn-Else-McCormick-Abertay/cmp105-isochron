#pragma once

static int nextFreeId = 0;

// This isn't perfect but works for about four billion objects so it'll do.
// Could cause problems if identifiers are created on different threads though.
class Identifier {
	int id;
public:
	Identifier();

	int getId();
};