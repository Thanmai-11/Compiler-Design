#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "lexer.c"

token t;
FILE* fp;
int err=0;

void start(),php_close(),php_open(),stmt(),stmt_list(),
var(),echo_stmt(),assign_stmt(),expr(),string();
void invalid(char* exp)
{
    printf("ERROR: Expected %s Received %s at row : %d col : %d\n",
    exp,t.name,t.row,t.col);
}
void match(char* token)
{
    if(strcmp(t.name,token)==0)
    {
        printf("<%s,%d,%d>\n",t.name,t.row,t.col);
        t=getnexttoken(fp);
    }
    else invalid(token);
}

void start()
{
    php_open();
    stmt_list();
    php_close();
    if(t.row==-1)
    printf("Accepted\n");
    else printf("Rejected\n");
    exit(0);
}
void php_open()
{
    match("<");
    match("?");
    match("php");
}
void php_close()
{
    match("?");
    match(">");
}
void stmt_list()
{
    if(strcmp(t.name,"echo")==0 || strcmp(t.name,"$")==0)
    {
        stmt();
        stmt_list();
    }
    else if(strcmp(t.name,"?")==0)
    return;
    else invalid("echo, $ or >");
}
void stmt()
{
    if(strcmp(t.name,"echo")==0)
    echo_stmt();
    else if(strcmp(t.name,"$")==0)
    assign_stmt();
    else invalid("echo or $");
}
void echo_stmt()
{
    match("echo");
    expr();
    match(";");
}
void assign_stmt()
{
    var();
    match("=");
    expr();
    match(";");
}
void expr()
{
    if(strcmp(t.name,"\"STRING_CONSTANT\"")==0)
    string();
    else if(strcmp(t.name,"IDENTIFIER")==0)
    match("IDENTIFIER");
    else if(strcmp(t.name,"$")==0)
    var();
    else invalid("\"STRING_CONSTANT\" , IDENTIFIER or $");
}
void var()
{
    match("$");
    match("IDENTIFIER");
}
void string()
{
    match("\"STRING_CONSTANT\"");
}
int main()
{
    char fname[20];
    printf("Enter the file name:\n");
    scanf("%s",fname);
    fp=fopen(fname,"r");
    t=getnexttoken(fp);
    start();
    fclose(fp);
    return 0;
}