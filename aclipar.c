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
#include <ustring.h>
#include <uassert.h>

static void
parse_ownable_state(
	struct CliRegistry       registry[1],
	struct CliOwnableContext context [1],
	struct CliArgData        arg_data[1],
	enum status              status  [1]
) {
	assert(arg_data);

	u32 *index;
	u32 count;
	const u8 **args = arg_data->args;

	assert(registry);
	assert(context);
	assert(arg_data);
	assert(status);

	index = &arg_data->index;
	count = arg_data->count;

	*status = OK;

	while (*index < count && OK == *status) {
		const u8 *arg = args[*index];
		verify_collection_tag(registry, arg, status);
		if (OK == *status) {
			printdbgln(b"Parsing collection...");
			parse_collection(context, arg_data,
					status);
			continue;
		}

		print(b"Arg is: ");
		println(arg);
		verify_toggle_tag(registry, arg, status);
		if (OK == *status) {
			printdbgln(b"Parsing toggle...");
			parse_toggle(context, arg_data, status);
			continue;
		}

		verify_action_tag(registry, arg, status);
		if (OK == *status) {
			printdbgln(b"Action detected...");
			*status = OK;
			break;
		}
		++(*index);
	}
}


void
parse_init(
	struct CliContext context[1],
	enum status       status     [1]
) {
	assert(context);
	assert(context->registry);
	assert(context->common_context);
	assert(context->args);
	assert(status);

	*status = OK;

	parse_ownable_state(
		context->registry,
		context->common_context,
		context->args,
		status
	);
}

/* TODO: Vague naming. */
static void
merge_collections(
	struct CliCollection target[1],
	struct CliCollection other [1],
	enum status          status[1]
) {
	umax i;

	assert(null != target);
	assert(null != other);
	assert(null != status);

	assert(null != target->name);
	assert(null != other->name);

	*status = OK;

	if (OK != streq(target->name, other->name)) {
		return;
	}
	
	if (target->starts + other->starts > CLI_COLLECTION_MAX_STARTS) {
		*status = GENERIC_ERR;
		return;
		/* Too many starting points to store. */
	}

	for (i = 0; i < other->starts; ++i) {
		target->start[target->starts+i]=other->start[i];
	}

	target->starts += other->starts;

	assert(target->starts <= CLI_COLLECTION_MAX_STARTS);

}

static void
splice_collections(
	struct CliCollection target[CLI_COLLECTION_COUNT],
	struct CliCollection other [CLI_COLLECTION_COUNT],
	enum status          status[1]
) {
	umax i = 0;

	assert(null != target);
	assert(null != other);
	assert(null != status);

	*status = OK;

	for(i = 0; i < CLI_COLLECTION_COUNT * CLI_COLLECTION_COUNT; ++i) {
		umax	t = i / CLI_COLLECTION_COUNT,
			o = i % CLI_COLLECTION_COUNT;

		assert(null != target[t].name);
		assert(null != other[o].name);

		merge_collections(target + t, other + o, status);

		if(GENERIC_ERR == *status) {
			return;
		}
	}
}

/* TODO: Nesting */
static void
splice_toggle(
	struct CliToggle *target,
	struct CliToggle *other,
	enum status status[1]
) {
	umax i = 0;

	assert(null != target);
	assert(null != other);
	assert(null != status);

	*status = OK;

	for(i = 0; i < CLI_TOGGLE_COUNT * CLI_TOGGLE_COUNT; ++i) {
		umax	o = i / CLI_TOGGLE_COUNT,
			t = i % CLI_TOGGLE_COUNT;

		assert(other[o].name);

		/* Register it if it's not present. */
		if(null == target[t].name) {
			target[t].name  = other[o].name;
			target[t].value = other[o].value;

			break;
		}
		assert(target[t].name);

		if(OK == streq(target[t].name, other[o].name)) {
			target[t].value |= other[o].value; 
		}
	}
}

/* TODO: Length, complexity, cognitive load*/
void
parse_callback(
	struct CliContext  context [1],
	struct CliCallback callback[1],
	enum status        status  [1]
) {
	umax idx;
	const u8 *arg;

	struct CliToggle *common_toggle, *owned_toggle;
	struct CliCollection *common_collection, *owned_collection;
	struct CliOwnableContext *common_context;
	struct CliRegistryCounters *registry_counter;
	struct CliRegistry *registry;

	assert(null != context);
	assert(null != context->common_context);
	assert(null != context->common_context->toggle);
	assert(null != context->args);
	assert(null != context->args->args);
	assert(context->args->index < context->args->count);
	assert(null != context->registry);
	assert(null != context->registry->action);
	assert(null != context->registry->counter);
	assert(null != context->args->args[context->args->index]);
	assert(null != callback);
	assert(null != callback->context);
	assert(null != callback->context->owned);
	assert(null != callback->context->owned->toggle);
	assert(null != status);
	
	common_context = context->common_context;
	common_toggle = common_context->toggle;
	common_collection = common_context->collection;

	owned_toggle = callback->context->owned->toggle;
	owned_collection = callback->context->owned->collection;

	registry = context->registry;

	registry_counter = registry->counter;
	arg = context->args->args[context->args->index];

	++context->args->index;
	*status = OK;
	
	assert(arg[0] == '-' && arg[1] == '-');
	assert(CLI_ACTION_COUNT == registry_counter->action);

	for (idx = 0; idx < CLI_ACTION_COUNT; ++idx) {
		assert(null != registry->action[idx].name);
		if (OK == streq(arg+2, registry->action[idx].name)) {
			goto found;
		}
	}

	*status = GENERIC_ERR;
	return;

found:

	assert(idx < CLI_ACTION_COUNT);
	assert(null != registry->action[idx].callback);
	callback->callback = registry->action[idx].callback;
	assert(null != callback->context);
	assert(null != callback->context->owned);
	parse_ownable_state(
		registry,
		callback->context->owned,
		context->args,
		status
	);

	splice_collections(owned_collection, common_collection, status);
	/* TODO: Fragility. */
	assert(OK == *status);

	splice_toggle(
		owned_toggle,
		common_toggle,
		status);
	
	/* TODO: Fragility. */
	assert(OK == *status);

	if(OK != *status) {
		return;
	}

	callback->context->arg = context->args;
	assert(null != registry->resource);
	callback->context->resource = registry->resource;

}
