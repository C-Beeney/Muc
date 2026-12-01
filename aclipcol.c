/*---------------------------------------------------------------------------|
|                                                                            |
|   Copyright 2026 Connor R Beeney                                           |
|                                                                            |
|   Licensed under the Apache License, Version 2.0 (the "License");          |
|   you may not use this file except in compliance with the License.         |
|   You may obtain a copy of the License at                                  |
|                                                                            |
|       http://www.apache.org/licenses/LICENSE-2.0                           |
|                                                                            |
|   Unless required by applicable law or agreed to in writing, software      |
|   distributed under the License is distributed on an "AS IS" BASIS,        |
|   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. |
|   See the License for the specific language governing permissions and      |
|   limitations under the License.                                           |
|                                                                            |
|---------------------------------------------------------------------------*/

#include <acli.h>
#include <ssys.h>
#include <uconio.h>
#include <uassert.h>
#include <ustring.h>

/* TODO: Length */
void
parse_collection(
	struct CliOwnableContext context  [1],
	struct CliArgData        arg      [1],
	enum status              rc       [1]
) {
	u8 index;
	const u8 *tag;
	struct CliCollection *this;
	
	assert(context);
	assert(arg);
	assert(rc);
	assert(arg->args);
	
	*rc = OK;
	
	assert(arg->index < arg->count);
	tag = arg->args[arg->index];
	assert(tag);
	
	/* Ensure collection tag really starts with "--" */
	assert('-' == tag[0] && '-' == tag[1]);
	
	/* Look for index of this collection in this context by name. */
	for (index = 0; index < context->counter->collection; ++index) {
		if (OK == streq(context->collection[index].name, tag + 2)) {
			goto found;
		}
	}
	
	assert(context->counter->collection == index);
	
	/* If every slot taken, collection tag not found. */
	if (CLI_COLLECTION_COUNT <= index) {
		*rc = !OK;
		return;
	}
	
	/* We need to register the new collection before continuing. */
	assert(context->counter->collection <= CLI_COLLECTION_COUNT);
	context->collection[index].name     = tag + 2;
	context->collection[index].starts = 0;
	++context->counter->collection;
	
found:
	this = context->collection + index;
	assert(OK == streq(this->name, tag+2));
	
	++arg->index; /* Consume name of collection. */
	if (arg->index >= arg->count) {
		printerrln(b"TEST: No items to collect!");
		abort();
		*rc = !OK;
		return;
	}
	
	assert(arg->index <= U32_MAX);
	
	if(this->starts == CLI_COLLECTION_MAX_STARTS) {
		assert(0 && "Too many collections of this type.");
	
		*rc = !OK;
		return;
	}
	
	assert(arg->index <= U16_MAX);
	this->start[this->starts] = (u16) arg->index;
	++this->starts;
	
	while (arg->index < arg->count && arg->args[arg->index][0] != '-') {
		++arg->index;
	}
	
	assert(*rc == OK);
}
