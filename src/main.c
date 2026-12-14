#define NOB_IMPLEMENTATION
#include <nob.h>
#undef NOB_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <setjmp.h>

#include <interpreter.h>
#include <libforth.h>


int main(int argc, char **argv)
{   
    Program_State program_state = {0};
    program_state.sp = program_state.stack;
    program_state.dp = program_state.data;
    program_state.base=10;
    sb_append_null(&program_state.source);
    
    populate_builtin_words(&program_state);
    load_library("lib/core.fth", &program_state);

    shift(argv, argc);
    while (argc)
    {
        char *arg = shift(argv, argc);
        if (strcmp(arg, "-st")==0) 
        {
            program_state.source.count=0;
            sb_append_cstr(&program_state.source, ": __post .s ;");
            sb_append_null(&program_state.source);
            program_state.parse_offset=0;
            call_word(get_word(&program_state.word_table, "interpret"), &program_state);
            program_state.source.count=0;
        }
        else
        {
            String_View source = sv_from_cstr(arg);
            if(sv_end_with(source, ".fth")) load_library(arg, &program_state);
            else
            {
                printf("unknown flag(%s)\n", arg);
                return 1;
            }
        }
    }

    if(!get_word(&program_state.word_table, "__pre"))
    {
        program_state.source.count=0;
        sb_append_cstr(&program_state.source, ": __pre ;");
        sb_append_null(&program_state.source);
        program_state.parse_offset=0;
        call_word(get_word(&program_state.word_table, "interpret"), &program_state);
        program_state.source.count=0;
    }

    if(!get_word(&program_state.word_table, "__post"))
    {
        program_state.source.count=0;
        sb_append_cstr(&program_state.source, ": __post ;");
        sb_append_null(&program_state.source);
        program_state.parse_offset=0;
        call_word(get_word(&program_state.word_table, "interpret"), &program_state);
        program_state.source.count=0;
    }


    printf("SMORTH v0.5\nby (re)tur(n) 0;\nthe bye word can be used at any time to quit\n");

    FORTH_entry(&program_state);

    sb_free(program_state.source);
    da_foreach(Execution_Token*, word, &program_state.word_table) free_word(*word);
    da_free(program_state.word_table);
    
    return 0;
}
