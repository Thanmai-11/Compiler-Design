#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "lexer.c"

token t;
FILE* fp;

void program(),declarations(),data_type(),
assign_stat(),identifier_list(),
identifier_list_prime(),identifier_list_prime_prime(),
statement_list(),statement(),expn(),eprime(),simple_exp(),
seprime(),term(),tprime(),factor(),decision_stat(),dprime(),
relop(),addop(),mulop();

void invalid(char* exp)
{
    printf("ERROR : Expected %s Received %s at row : %d , col : %d\n",
    exp,t.lexeme,t.row,t.col);
    exit(0);
}
void match(char* token)
{
    if(strcmp(t.lexeme,token)==0 || strcmp(t.type,token)==0)
    {
        printtoken(t);
        t=getnexttoken(fp);
    }
    else invalid(token);
}
void program()
{
    match("main");
    match("(");
    match(")");
    match("{");
    declarations();
    statement_list();
    match("}");
    if(t.row==-1)
    printf("Successful, parsing complete\n");
    else invalid("EOF");
}
void declarations()
{
    if(strcmp(t.lexeme,"int")==0 || strcmp(t.lexeme,"char")==0)
    {
        data_type();
        identifier_list();
        match(";");
        declarations();
    }
    else if(strcmp(t.type,"id")==0 || strcmp(t.lexeme,"if")==0 
    || strcmp(t.lexeme,"}")==0)
    return;
    else invalid("type, id, if or }");
}
void data_type()
{
    if(strcmp(t.lexeme,"int")==0)
    match("int");
    else if(strcmp(t.lexeme,"char")==0)
    match("char");
    else invalid("int or char");
}
void identifier_list()
{
    match("id");
    identifier_list_prime();
}
void identifier_list_prime()
{
    if(strcmp(t.lexeme,",")==0)
    {
        match(",");
        identifier_list();
    }
    else if(strcmp(t.lexeme,"[")==0)
    {
        match("[");
        match("num");
        match("]");
        identifier_list_prime_prime();
    }
    else if(strcmp(t.lexeme,";")==0)
    return;
    else invalid("id, [ or ;");
}
void identifier_list_prime_prime()
{
    if(strcmp(t.lexeme,",")==0)
    {
        match(",");
        identifier_list();
    }
    else if(strcmp(t.lexeme,";")==0)
    return;
    else invalid(", or ;");
}
void statement_list()
{
    if(strcmp(t.type,"id")==0 || strcmp(t.lexeme,"if")==0)
    {
        statement();
        statement_list();
    }
    else if(strcmp(t.lexeme,"}")==0)
    return;
    else invalid("id, if or }");
}
void statement()
{
    if(strcmp(t.type,"id")==0)
    {
        assign_stat();
        match(";");
    }
    else if(strcmp(t.lexeme,"if")==0)
    decision_stat();
    else invalid("id or if");
}
void assign_stat()
{
    match("id");
    match("=");
    expn();
}
void expn()
{
    simple_exp();
    eprime();
}
void eprime()
{
    if(strcmp(t.lexeme,"==")==0 || 
    strcmp(t.lexeme,"!=")==0 || strcmp(t.lexeme,"<=")==0 || 
    strcmp(t.lexeme,">=")==0 || strcmp(t.lexeme,">")==0 || 
    strcmp(t.lexeme,"<")==0)
    {
        relop();
        simple_exp();
    }
    else if(strcmp(t.lexeme,";")==0 || strcmp(t.lexeme,")")==0)
    return;
    else invalid("relop or ;");
}
void simple_exp()
{
    term();
    seprime();
}
void seprime()
{
    if(strcmp(t.lexeme,"+")==0 || strcmp(t.lexeme,"-")==0)
    {
        addop();
        term();
        seprime();
    }
    else if(strcmp(t.lexeme,"==")==0 || 
    strcmp(t.lexeme,"!=")==0 || strcmp(t.lexeme,"<=")==0 || 
    strcmp(t.lexeme,">=")==0 || strcmp(t.lexeme,">")==0 || 
    strcmp(t.lexeme,"<")==0 || strcmp(t.lexeme,";")==0 || strcmp(t.lexeme,")")==0)
    return;
    else invalid("+,-,;,) or relop");
}
void term()
{
    factor();
    tprime();
}
void tprime()
{
    if(strcmp(t.lexeme,"*")==0 || strcmp(t.lexeme,"/")==0
    || strcmp(t.lexeme,"%")==0)
    {
        mulop();
        factor();
        tprime();
    }
    else if(strcmp(t.lexeme,"==")==0 || 
        strcmp(t.lexeme,"!=")==0 || strcmp(t.lexeme,"<=")==0 || 
        strcmp(t.lexeme,">=")==0 || strcmp(t.lexeme,">")==0 || 
        strcmp(t.lexeme,"<")==0 || strcmp(t.lexeme,"+")==0 ||strcmp(t.lexeme,"-")==0
        || strcmp(t.lexeme,";") || strcmp(t.lexeme,")"))
        return;
    else invalid("id,num,mulop,;,) or relop");
}
void factor()
{
    if(strcmp(t.type,"id")==0)
    match("id");
    else if(strcmp(t.type,"num")==0)
    match("num");
    else invalid("id or num");
}
void decision_stat()
{
    match("if");
    match("(");
    expn();
    match(")");
    match("{");
    statement_list();
    match("}");
    dprime();
}
void dprime()
{
    if(strcmp(t.lexeme,"else")==0)
    {
        match("else");
        match("{");
        statement_list();
        match("}");
    }
    else if(strcmp(t.type,"id")==0 || strcmp(t.lexeme,"if")==0 
        || strcmp(t.lexeme,"}")==0)
        return;
    else invalid("id, if , else or }");
}
void relop()
{
    if(strcmp(t.lexeme,"==")==0)
    match("==");
    else if(strcmp(t.lexeme,"!=")==0)
    match("!="); 
    else if(strcmp(t.lexeme,"<=")==0)
    match("<=");
    else if(strcmp(t.lexeme,">=")==0)
    match(">=");
    else if(strcmp(t.lexeme,">")==0)
    match(">");
    else if(strcmp(t.lexeme,"<")==0)
    match("<");
    else invalid("relop");
}
void addop()
{
    if(strcmp(t.lexeme,"+")==0)
    match("+");
    else if(strcmp(t.lexeme,"-")==0)
    match("-");
    else invalid("addop");
}
void mulop()
{
    if(strcmp(t.lexeme,"*")==0)
    match("*");
    else if(strcmp(t.lexeme,"/")==0)
    match("/");
    else if(strcmp(t.lexeme,"%")==0)
    match("%");
    else invalid("mulop");
}
int main()
{
    char fname[100];
    printf("Enter the file name:\n");
    scanf("%s",fname);
    fp=fopen(fname,"r");
    t=getnexttoken(fp);
    program();
    fclose(fp);
    return 0;
}