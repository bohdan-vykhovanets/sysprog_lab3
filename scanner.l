%{
#include <stdio.h>
#include <string.h>
#include "parser.h"
%}

%option noyywrap

%%

"VAR"           { return VAR; }
"PRINT"         { return PRINT; }
[a-zA-Z_][a-zA-Z0-9_]* { 
    yylval.id = strdup(yytext);
    return ID; 
}
[0-9]+          { 
    yylval.value = atoi(yytext);
    return NUMBER; 
}
"+"             { return '+'; }
"-"             { return '-'; }
"*"             { return '*'; }
"/"             { return '/'; }
"="             { return '='; }
"("             { return '('; }
")"             { return ')'; }
";"             { return ';'; }

[ \t\n]+        ;

.               { fprintf(stderr, "Undefined symbol '%s'\n", yytext); }

%%
