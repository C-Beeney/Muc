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
#include <uassert.h>
#include <ustring.h>
#include <uconio.h>

/**
 * @brief Verify user-initialisation of CLI registers.
 * 
 * Make sure user-initialisation of CLI registers aligns with configurations
 * defined within ccli.h, and ensure no expected values equal null.
 * 
 * @param context       [in] CLI Context to verify
 * 
 * @note This is a debug function. To disable, compile with NDEBUG.
 */
void
register_verify(
	const struct CliContext context[1]
) {
	umax index;

	const struct CliRegistry *registry;
	const struct CliRegistryCounters *counter;

	assert(context);

	assert(context->registry);
	registry = context->registry;

	assert(registry->counter);
	counter = registry->counter;

	assert(counter->action     == CLI_ACTION_COUNT);
	assert(counter->collection == CLI_COLLECTION_COUNT);
	assert(counter->resource   == CLI_RESOURCE_COUNT);
	assert(counter->toggle     == CLI_TOGGLE_COUNT);

	assert(registry->action);
	assert(registry->collection);
	assert(registry->resource);
	assert(registry->toggle);

	for (index = 0; index < counter->action; ++index) {
		assert(registry->action[index].name);
		assert(registry->action[index].callback);
	}

	for (index = 0; index < counter->collection; ++index) {
		assert(registry->collection[index].name);
	}

	for (index = 0; index < counter->resource; ++index) {
		assert(registry->resource[index].name);
	}

	for(index = 0; index < counter->toggle; ++index) {
		assert(registry->toggle[index].name);
	}
}

void
verify_action_tag(
	const struct CliRegistry registry[1],
	const u8                 name    [] ,
	enum status              rc      [1]
) {
	const struct CliAction *action;
	const struct CliRegistryCounters *counter;
	umax index;

	assert(registry);

	assert(registry->action);
	action = registry->action;
	
	assert(registry->counter);
	counter = registry->counter;

	assert(name);
	assert('-' == name[0] && '-' == name[1]);

	*rc = OK;

	for (index = 0; index < counter->action; ++index) {
		*rc = streq(action[index].name, name + 2);
		if (OK == *rc) {
			return;
		}
	}
}

void
verify_collection_tag(
	const struct CliRegistry   registry [1],
	const u8                   name     [] ,
	enum status                status   [1]
) {
	const struct CliCollection *collections;
	const struct CliRegistryCounters *counter;
	umax index;

	assert(null != registry);
	assert(null != name);
	assert(null != status);

	assert(null != registry->collection);
	collections = registry->collection;

	assert(null != registry->counter);
	counter = registry->counter;

	*status = !OK;

	if ('-' != name[0] || '-' != name[1]) {
		return;
	}

	for (index = 0; index < counter->collection; ++index) {
		*status = streq(collections[index].name, name + 2);
		if (OK == *status) {
			print(b"Test: ");
			print(collections[index].name);
			print(b" : ");
			println(name + 2);
			return;
		}
	}
}

void
verify_toggle_tag(
	const struct CliRegistry registry    [1],
	const u8                 name        [] ,
	enum status              status      [1]
) {
	const struct CliToggle *toggles;
	const struct CliRegistryCounters *counter;
	umax index;

	assert(null != registry);
	assert(null != name);
	assert(null != status);

	assert(registry->toggle);
	toggles = registry->toggle;

	assert(registry->counter);
	counter = registry->counter;

	*status = !OK;

	if ('-' != name[0] || '-' != name[1]) {
		return;
	}

	for (index = 0; index < counter->toggle; ++index) {
		*status = streq(toggles[index].name, name + 2);
		if (OK == *status) { return; }
	}
}
