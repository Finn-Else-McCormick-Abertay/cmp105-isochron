#include "Identifier.h"

Identifier::Identifier() {
	id = nextFreeId;
	nextFreeId++;
}

int Identifier::getId() { return id; }