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

/* Maybe we should change that!!! */
/* This assumes you are actually parsing a real, correct toggle! */
void
parse_toggle(
        struct CliOwnableContext *context,
        struct CliArgData        *arg,
        enum status               rc[1]
) {
        u8 index;

        assert(context);
        assert(context->counter->toggle <= CLI_TOGGLE_COUNT);
        assert(context->toggle);
        assert(rc);

        *rc = OK;

        for(    index = 0;
                index < context->counter->toggle;
                ++index
        ) {
                assert(index <= CLI_TOGGLE_COUNT);
                assert(context->toggle[index].name);
                assert(arg->index < arg->count);
                assert(arg->args[arg->index]);
                if(streq(context->toggle[index].name, arg->args[arg->index])
                ) {
                        context->toggle[index].value=1;
                        ++arg->index;
                        return;
                }
        }

        /* If every slot taken, toggle not found. */
        if(CLI_TOGGLE_COUNT <= context->counter->toggle
        ) {
                *rc = !OK;
                ++arg->index;
                return;
        }

        index = context->counter->toggle;
        context->toggle[index].name = arg->args[arg->index] + 2;
        context->toggle[index].value = 1;
        ++context->counter->toggle;
        ++arg->index;

        return;

}