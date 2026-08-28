%{
    #include<stdio.h>
    #include<stdlib.h>
%}
digit [0-9]
number {digit}+
letter [a-zA-Z_]
id {letter}({letter}|{digit})*
%%

[ \t\n] {;}
^#[^\n]* {;}
"//".* {;}
"/*"([^*]|\*+[^*/])*\*+"/" {;}

\"([^\\\"]|\\.)*\" {printf("str_literal");}
\'([^\\\']|\\.)\' {printf("char_literal");}

"int"|"float"|"char"|"main"|"if"|"else" {printf("%s",yytext);}

{id} {printf("id");}

{number} {printf("num");}

"=="|"!="|">="|"<=" {printf("%s",yytext);}

">"|"<"|"="|"!" {printf("%c",yytext[0]);}

"("|")"|"{"|"}"|"["|"]" {printf("%c",yytext[0]);}

"+"|"-"|"*"|"/"|"%" {printf("%c",yytext[0]);}

";"|"," {printf("%c",yytext[0]);}

. {printf("invalid\n");exit(0);}

%%
int main()
{   
    yylex();
    return 0;
}
int yywrap()
{
    return 1;
}