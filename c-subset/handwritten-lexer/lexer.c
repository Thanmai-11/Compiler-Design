#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

typedef struct 
{
    int row,col;
    char lexeme[20],type[20];
}token;

int row=1,col=1;

// void printtoken(token t)
// {
//     if(strcmp(t.lexeme,"EOF")==0) return;
//     if(strcmp(t.type,"id")==0)
//     printf("id");
//     else if(strcmp(t.type,"num")==0)
//     printf("num");
//     else printf("%s",t.lexeme);
// }

int iskeyword(char* c)
{
    return (!strcmp(c,"int") || !strcmp(c,"float") ||
            !strcmp(c,"char") || !strcmp(c,"main") ||
            !strcmp(c,"if") || !strcmp(c,"else"));
}

void retract(FILE* fp,char c)
{
    if(c==EOF) return;
    fseek(fp,-1,SEEK_CUR);
    if(c=='\n') row--;
    else col--;
}

char getChar(FILE* fp)
{
    char c=getc(fp);
    if(c=='\n')
    {
        row++;
        col=1;
    }
    else col++;
    return c;
}


token getnexttoken(FILE* fp)
{
    char c;
    int i=0;
    token t;

    while((c=getChar(fp))!=EOF)
    {
        //1.Whitespaces
        if(isspace(c)) continue;
        //2.PPDs
        if(c=='#')
        {
            while((c=getChar(fp))!='\n' && c!=EOF);
            continue;
        }
        //3.Comments
        if(c=='/')
        {
            char d=getChar(fp);
            if(d=='/')
            {
                while((c=getChar(fp))!='\n' && c!=EOF);
                continue;
            }
            else if(d=='*')
            {
                while(1)
                {
                    c=getChar(fp);
                    if(c=='*' && (c=getChar(fp))=='/')
                    break;
                }
                continue;
            }
            else
            {
                retract(fp,c);
                t.lexeme[0]='/';
                t.lexeme[1]='\0';
                t.type[0]='/';
                t.row=row; t.col=col;
                return t;
            }
        }
        //4.Identifier and keywords
        if(isalpha(c) || c=='_')
        {
            t.lexeme[i++]=c;
            while(isalnum(c=getChar(fp)) || c=='_')
            t.lexeme[i++]=c;
            t.lexeme[i]='\0';
            retract(fp,c);
            if(iskeyword(t.lexeme))
            strcpy(t.type,"keyword");
            else strcpy(t.type,"id");
            t.row=row; t.col=col;
            return t;
        }
        //5.Numbers
        if(isdigit(c))
        {
            t.lexeme[i++]=c;
            while(isdigit(c=getChar(fp)))
            t.lexeme[i++]=c;
            t.lexeme[i]='\0';
            retract(fp,c);
            strcpy(t.type,"num");
            t.row=row; t.col=col;
            return t;
        }
        //6.Operators
        if(c=='!' || c=='>' || c=='<' || c=='=')
        {
            t.lexeme[i++]=c;
            char d=getChar(fp);
            if(d=='=')
            t.lexeme[i++]=c;
            else retract(fp,d);
            t.lexeme[i]='\0';
            strcpy(t.type,t.lexeme);
            t.row=row; t.col=col;
            return t;
        }
        //7.Special symbols
        if(strchr("+-*/%()[]{};,",c))
        {
            t.lexeme[i++]=c;
            t.lexeme[i]='\0';
            t.row=row;
            t.col=col;
            strcpy(t.type,t.lexeme);
            return t;
        }
        //8.String literals(if to skip)
        // if(c=='"')
        // {
        //     while((c=getchar(fp))!='"' && c!=EOF);
        //     continue;
        // }
        //8.String literals
        if(c=='"')
        {
            t.lexeme[i++]=c;
            while((c=getChar(fp))!='"' && c!=EOF)
            t.lexeme[i++]=c;
            t.lexeme[i++]='"';
            t.lexeme[i]='\0';
            t.row=row; t.col=col;
            strcpy(t.type,"str_literal");
            return t;
        }
        //9.Character literal
        if(c=='\'')
        {
            t.lexeme[i++]=c;
            c=getChar(fp);
            t.lexeme[i++]=c;
            c=getChar(fp);
            t.lexeme[i++]=c;
            t.lexeme[i]='\0';
            t.row=row; t.col=col;
            strcpy(t.type,"char_literal");
            return t;
        }
    }
    strcpy(t.lexeme,"EOF");
    strcpy(t.type,"EOF");
    t.row=-1;
    t.col=-1;
    return t;
}
// int main()
// {
//     FILE* fp;
//     char fname[10];
//     printf("Enter the file name:\n");
//     scanf("%s",fname);
//     fp=fopen(fname,"r");
//     token t=getnexttoken(fp);
//     while(t.row!=-1)
//     {
//         t=getnexttoken(fp);
//         printtoken(t);
//     }
//     fclose(fp);
// }