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

/**
 * @brief Initialise collection iterator.
 * 
 * Prepare iterator for iteration over a named CLI collection.
 * 
 * @param it   [out] Iterator to initialize
 * @param ctx  [in]  Callback context
 * @param name [in]  Collection name (e.g., "with", "as")
 * 
 * @return OK on success, or COLLECTION_NOT_FOUND on failure.
 * 
 * @note Buffers from cli_collection_next() are static. Not thread-safe.
 * 
 * @see cli_collection_next, cli_collection_reset, cli_collection_change
 */
enum status
collection_begin(
	struct CliCollectionIterator    it [1],
	const struct CliCallbackContext ctx[1],
	const u8 name[]
) {
	u8 idx;

	assert(null != it);
	assert(null != ctx);
	assert(null != ctx->owned);
	assert(null != ctx->owned->counter);
	assert(null != name);

	assert(null != ctx->owned->collection);

	it->chunk = 0;
	it->offset = 0;
	it->ctx = ctx;
	it->collection = null;

	for (idx = 0; idx < ctx->owned->counter->collection; ++idx) {
		const struct CliCollection *collection =
				ctx->owned->collection + idx;

		assert(collection->name);

		if (OK == streq(collection->name, name)) {
			it->collection = collection;
			break;
		}
	}

	if (idx == ctx->owned->counter->collection) {
		return COLLECTION_NOT_FOUND;
	}

	assert(null != it->collection);
	assert(null != it->collection->name);

	return OK;
}

const u8*
collection_next(
	struct CliCollectionIterator it[1]
) {
	u32 index;

	assert(null != it);
	assert(null != it->collection);
	assert(null != it->collection->start);
	assert(it->chunk < it->collection->starts);
	assert(it->collection->start[it->chunk] <= U32_MAX - it->offset);
	index = it->collection->start[it->chunk] + it->offset;

	assert(null != it->ctx);
	assert(null != it->ctx->arg);
	assert(index <= it->ctx->arg->count);
	assert(null != it->ctx->arg->args);

	assert(index != it->ctx->arg->count || it->ctx->arg->args[index]);
	assert(index != it->ctx->arg->count ||
			it->ctx->arg->args[index][0]);

	if (index == it->ctx->arg->count ||
			it->ctx->arg->args[index][0]=='-') {
		it->offset = 0;
		++it->chunk;

		if (it->chunk == it->collection->starts) {
			return null;
		}

		index = it->collection->start[it->chunk];
		assert(index < it->ctx->arg->count);
	}

	assert(it->offset < U16_MAX);
	++it->offset;

	assert(index != it->ctx->arg->count || it->ctx->arg->args[index]);
	assert(index != it->ctx->arg->count ||
			it->ctx->arg->args[index][0]);

	assert('-' != it->ctx->arg->args[index][0]);

	return it->ctx->arg->args[index];
}

void
collection_reset(
	struct CliCollectionIterator it[1]
) {
	assert(null != it);

	it->chunk = it->offset = 0;
}

enum status
collection_change(
	struct CliCollectionIterator *it,
	const u8 *name
) {
	enum status status;

	assert(null != it);
	assert(null != it->ctx);
	assert(null != name);

	status = collection_begin(it, it->ctx, name);
	return status;
}

u8
toggle_get(
        const struct CliCallbackContext ctx[1],
        const u8 *name
) {
	umax i;

	assert(null != ctx);
	assert(null != name);

	assert(null != ctx->owned);
	assert(null != ctx->owned->counter);
	assert(null != ctx->owned->toggle);

	for(i = 0; i < ctx->owned->counter->toggle; ++i) {
		assert(null != ctx->owned->toggle + i);

		const struct CliToggle *this = ctx->owned->toggle + i;
		
		assert(null != this->name);

		if(OK == streq(this->name, name)) {
			assert(this->value == 0 ||
					this->value == 1);
			return this->value;
		}
	}


	printerrln(b"Toggle name not found.");
	abort();

	return unreachable;
}

void
execute_callback(
	struct CliCallback callback[1],
	enum status        status  [1]
) {

	assert(null != callback);
	assert(null != callback->callback);
	assert(null != callback->context);
	assert(null != status);

	callback->callback(callback->context, status);
}
