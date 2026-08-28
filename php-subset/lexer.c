#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
typedef struct 
{
    int row,col;
    char name[20];
}token;

int row=1,col=1;

void retract(FILE* fp,char c)
{
    if(c==EOF) return;
    fseek(fp,-1,SEEK_CUR);
    if(c=='\n')
    row--;
    else col--;
}
char getChar(FILE* fp)
{
    char c=fgetc(fp);
    if(c=='\n')
    {
        row++;
        col=1;
    }
    else col++;
    return c;
}
int iskeyword(char* c)
{
    return (!strcmp(c,"php") || !strcmp(c,"echo"));
}

token getnexttoken(FILE* fp)
{
    char c;
    token t;
    int i=0;

    while((c=getChar(fp))!=EOF)
    {
        //1. Whitespaces
        if(isspace(c)) continue;

        //2. Identifiers/Keywords
        if(isalpha(c) || c=='_')
        {
            int st_row=row;
            int st_col=col;
            t.name[i++]=c;
            while(isalnum((c=getChar(fp))) && c!=EOF)
            t.name[i++]=c;
            retract(fp,c);
            t.name[i]='\0';
            if(!iskeyword(t.name))
            strcpy(t.name,"IDENTIFIER");
            t.row=st_row;
            t.col=st_col;
            return t;
        }

        //3. Operators and symbols
        if(c=='=' || c=='$' || c=='>' || c=='<' || c=='?' || c==';')
        {
            t.row=row;
            t.col=col;
            t.name[i++]=c;
            t.name[i]='\0';
            return t;
        }

        //4. String literals
        if(c=='"')
        {
            int st_row=row;
            int st_col=col;
            t.name[i++]=c;
            while((c=getChar(fp))!='"' && c!=EOF)
            t.name[i++]=c;
            t.name[i++]='"';
            t.name[i++]='\0';
            strcpy(t.name,"\"STRING_CONSTANT\"");
            t.row=st_row;
            t.col=st_col;
            return t;
        }
    }
    strcpy(t.name,"EOF");
    t.row=-1;
    t.col=-1;
    return t;
}

// int main()
// {
//     char fname[20];
//     FILE* fp;
//     printf("Enter the file name:\n");
//     scanf("%s",fname);
//     fp=fopen(fname,"r");
//     token t=getnexttoken(fp);
//     while(t.row!=-1)
//     {
//         printf("%s",t.name);
//         t=getnexttoken(fp);
//     }
//     fclose(fp);
//     return 0;
// }