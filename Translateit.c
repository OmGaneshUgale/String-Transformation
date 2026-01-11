#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<string.h>

#define Space ' '
#define EOT '\0'
#define EOL '\n'
#define isSpace(x) (x==Space)
#define isNewLine(x) (x==EOL)
#define sAlpha(x) (x>='a' && x<='z')
#define bAlpha(x) (x>='A' && x<='Z')
#define Alpha(x) (sAlpha(x) || bAlpha(x))
#define isNum(x) (x>='0' && x<='9')
#define AlNum(x) (Alpha(x) || isNum(x))
#define isColon(x) (x==':')
#define isDollar(x) (x=='$')
#define isEOT(x) (x==EOT)
#define isEOL(x) (x==EOL)
#define isr64(x) (x=='X')
#define isr32(x) (x=='W')
#define ctod(x) ((int)x - '0')
#define reg(x) (x>=0 && x<=32)
#define oParen '('
#define cParen ')'
#define isOparen(x) (x==oParen)
#define isCparen(x) (x==cParen)
#define isBranch(x) (x=='b')
#define isAdd(x) (x=='+')
#define isSub(x) (x=='-')
#define isMul(x) (x=='*')
#define isArrH(x) (x=='<')
#define isArrT(x) (x=='-')
#define rArw(x) (x=='>')
#define isEqual(x) (x=='=')
#define isNot(x) (x=='!')
#define isHash(x) (x=='#')
#define isF(x) (x=='F')
#define isP(x) (x=='P')
#define isM(x) (x=='m')
#define isE(x) (x=='e')
#define isR(x) (x=='r')
#define isT(x) (x=='t')
#define isU(x) (x=='u')
#define isN(x) (x=='n')
#define isC(x) (x=='C')
#define isB(x) (x=='B')
#define NINTYNINE 99
#define ZERO 0
#define EIGHT 8
#define TEN 10

enum WordType
{
	Unknown, EndOfText, Newline, Sbrname, Label, R64, R32, NOP, Return, LT, GT, LE, GE, NEQ, EQ,
	Arw, Oparen, Cparen, PArw, SArw, MArw, Mem, FP, Imm, Br, Add, Sub, Mul,LShArw, RShArw, LSh, RSh
};

const char* wordtotype[]={
	"Unknown", "EndOfText", "Newline", "Sbrname", "Label", "R64", "R32", "NOP", "Return", "CB", "LT", "GT", "LE", "GE", "NEQ", "EQ",
        "Arw", "Oparen", "Cparen", "PArw", "SArw", "MArw", "Mem", "FP", "Imm", "Br", "Add", "Sub", "Mul","LShArw", "RShArw", "LSh", "RSh"
};

bool sbrgoing;
char c;
int m;

typedef enum WordType WordType;
typedef struct S1Data S1Data;
/***************************************************/
	char wcpy[100];
	unsigned int lnocpy;
/***************************************************/

struct S1Data
{
	char *s;
	unsigned int cur;
	char w[100];
	WordType wt;
	unsigned int lno;
	bool label;
	int value;
};

/****************************************************************/

typedef struct Subroutine
{
	char name[100];
	int lno;
	bool declare;
}Subroutine;

typedef struct Label1
{
	char name[100];
	int lno;
	bool declare;
}Label1;

struct Data2
{
	Subroutine sbr[100];
	int sbrcnt;
	Label1 label[100];
	int labelcnt;
};
typedef struct Data2 Data2;

void printData2(Data2 d)
{
	for(int i=0;i<d.sbrcnt;i++)
	{
		printf("Entry No. %d \nname : %s\nline number : %d\ndeclare : %d\nsbrcnt : %d\n\n",i,d.sbr[i].name,d.sbr[i].lno,d.sbr[i].declare,d.sbrcnt);
	}
}

void resetlabel(Data2* m)  //reset it after new subroutine starts
{
	m->labelcnt = 0;
}

int searchsbr(S1Data* d, Data2* m)
{
	int i = 0;
	while(i!=m->sbrcnt)
	{
		if(strcmp(m->sbr[i].name, wcpy) == 0)
			return i;
		i++;		
	}
	return -1;
}

int searchlabel(S1Data* d, Data2* m)
{
	int i = 0;
	while(i!=m->labelcnt)
	{
		if(strcmp(m->label[i].name, wcpy)==0)
			return i;
		i++;
	}
	return -1;
}

void declaresbr(S1Data* d, Data2* m)
{
	int found = searchsbr(d, m);
	if(found<0)
	{
		strcpy(m->sbr[m->sbrcnt].name, wcpy);
		m->sbr[m->sbrcnt].lno = lnocpy;
		m->sbr[m->sbrcnt].declare = true;
		m->sbrcnt++;
	}
	else if(found>=0)
	{
		if(m->sbr[found].declare != true)
		{
			m->sbr[found].declare = true;
		}
		else if(m->sbr[found].declare == true)
		{
			printf("\n%s Subroutine is tried to be declared again, before declared at %d and %d\n", m->sbr[found].name, m->sbr[found].lno, found);
			exit(1);
		}
	}
}

void declarelabel(S1Data *d, Data2* m)
{
	int found = searchlabel(d, m);
	if(found<0)
	{
		strcpy(m->label[m->labelcnt].name, wcpy);
		m->label[m->labelcnt].lno = lnocpy;
		m->label[m->labelcnt].declare = true;
		m->labelcnt++;
	}
	else if(found>=0)
	{
		if(m->label[found].declare == true)
		{
			printf("\n%s label is tried to be declared again, before declared at %d and %d", m->label[found].name, m->label[found].lno, found);
			exit(1);
		}
		else if(m->label[found].declare == false)
			m->label[found].declare = true;
	}
}

void usedsbr(S1Data *d, Data2* m)
{
	int found = searchsbr(d, m);
	if(found<0)
	{
		strcpy(m->sbr[m->sbrcnt].name, wcpy);
                m->sbr[m->sbrcnt].lno = lnocpy;
                m->sbr[m->sbrcnt].declare = false;
                m->sbrcnt++;
	}
}

void usedlabel(S1Data* d, Data2* m)
{
	int found = searchlabel(d, m);
	if(found<0)
	{
		strcpy(m->label[m->labelcnt].name, wcpy);
                m->label[m->labelcnt].lno = lnocpy;
                m->label[m->labelcnt].declare = false;
                m->labelcnt++;
	}
}

void chkallsbr(Data2* m)
{
	int i = 0;
	while(i<m->sbrcnt)
	{
		if(m->sbr[i].declare == 0)
		{
			printf("\n%s Subroutine not declared but used at %d line", m->sbr[i].name, m->sbr[i].lno);
			exit(1);
		}
		i++;
	}
}

void chkalllabel(Data2* m)
{
	int i = 0;
	while(i!=m->labelcnt)
	{
		if(m->label[i].declare == false)
		{
			printf("\n%s Label not declared but used at %d line", m->label[i].name, m->label[i].lno);
			exit(1);
		}
		i++;
	}
}

/****************************************************************/
//Translation data : 
/****************************************************************/
enum Instype
{
        SBRSTART, START, END, SBREND, STR, LOAD, MOV, ADD, SUB, MUL, LSL, LSR, 
	PArwi, SArwi, MArwi, LSLArw, LSRArw, SBRCall, LABELCall, LABEL, RET, CMP, CB
};

const char* Instypea[]={"SBRSTART", "START", "END", "SBREND", "STR", "LOAD", "MOV", "ADD", "SUB", "MUL", "LSL", "LSR",
        "PArwi", "SArwi", "MArwi", "LSLArw", "LSRArw", "SBRCall", "LABELCall", "LABEL", "RET", "CMP", "CB" };
typedef enum Instype Instype;

struct Instruction
{
	Instype instype;
	char op1[100], op2[100], op3[100];
	int sbrno;
};
typedef struct Instruction Instruction;

struct Translate
{
	Instruction ins[1000];
	int inscnt;
};
typedef struct Translate Translate;

struct Tokeep
{
	Instype instype;
	char op1[100], op2[100], op3[100];
};
typedef struct Tokeep Tokeep;

int sbrno;
char code[10000];
/****************************************************************/

void resettokeep(Tokeep* k)
{
	k->op1[0] = '\0';
	k->op2[0] = '\0';
	k->op3[0] = '\0';
}

void printtranslate(Translate* t, Data2* d)
{
	int i = 0; 
	for(i = 0; i != t->inscnt; i++)
	{
		printf("\nInstype : %s\nOP1 : %s\tOP2 : %s\tOP3 : %s\tSbr : %s\n", Instypea[t->ins[i].instype], t->ins[i].op1, t->ins[i].op2, t->ins[i].op3, d->sbr[t->ins[i].sbrno].name);
	}
}

void addins(Translate* t, Tokeep* k)
{
	t->ins[t->inscnt].instype = k->instype;
	strcpy(t->ins[t->inscnt].op1, k->op1);
	strcpy(t->ins[t->inscnt].op2, k->op2);
	strcpy(t->ins[t->inscnt].op3, k->op3);
	t->ins[t->inscnt].sbrno = sbrno;
	t->inscnt++;
}

void translateins(Translate* t, Data2* d)
{
	int i = 0;
	while(i != t->inscnt)
	{
		if(t->ins[i].instype == SBRSTART)
		{
			//d->sbr[t->ins[i].sbrno].name[0] = '_';
			//strcat(code, d->sbr[t->ins[i].sbrno].name);
			t->ins[i].op1[0] = '_';
			strcat(code, t->ins[i].op1);
			strcat(code, " : \nSTR FP, [SP, #-8]! \nSTR LR, [SP, #-8]!\nMOV FP, SP\n");
		}
		else if(t->ins[i].instype == SBREND)
		{
			strcat(code, "end");
			t->ins[i].op1[0] = '_';
			d->sbr[t->ins[i].sbrno].name[0] = '_';
			strcat(code, d->sbr[t->ins[i].sbrno].name);
			strcat(code, " : \nMOV SP, FP\nLDR LR, SP, #8\nLDR FP, SP, #8\nRET\n");
		}
		else if(t->ins[i].instype == START)
		{
			strcat(code, "_start : \nMOV X0, #1\nBL putfirstsbrnamehere\nMOV W8, #93\nSVC #0\nRET\n");
		}
		else if(t->ins[i].instype == END)
		{
			strcat(code, "\nend");
		}
		else if(t->ins[i].instype == STR)
		{
			strcat(code, "STR ");
			strcat(code, "[ ");
			strcat(code, t->ins[i].op1);
			strcat(code, ", ");
			strcat(code, t->ins[i].op2);
			strcat(code, " ], ");
			strcat(code, t->ins[i].op3);
		}
		else if(t->ins[i].instype == LOAD)
		{
			strcat(code, "LDR ");
			strcat(code, t->ins[i].op1);
			strcat(code, ", ");
			strcat(code, "[ ");
			strcat(code, t->ins[i].op2);
			strcat(code, ", ");
			strcat(code, t->ins[i].op3);
			strcat(code, " ] ");
		}
		else if(t->ins[i].instype == MOV)
		{
			strcat(code, "MOV ");
			strcat(code, t->ins[i].op1);
			strcat(code, ", ");
			strcat(code, t->ins[i].op2);
		}
		else if(t->ins[i].instype == ADD ||t->ins[i].instype == SUB ||t->ins[i].instype ==  MUL || t->ins[i].instype == LSL || t->ins[i].instype == LSR)
		{
			strcat(code, Instypea[t->ins[i].instype]);
			strcat(code, " ");
			strcat(code, t->ins[i].op1);
			strcat(code, ", ");
			strcat(code, t->ins[i].op2);
			strcat(code, ", ");
			strcat(code, t->ins[i].op3);
		}
		else if(t->ins[i].instype == PArwi || t->ins[i].instype == SArwi || t->ins[i].instype == MArwi || t->ins[i].instype == LSLArw || t->ins[i].instype == LSRArw)
		{
			if(t->ins[i].instype == PArwi)
			{
				strcat(code, "ADD ");
			}
			else if(t->ins[i].instype == SArwi)
                        {
                                strcat(code, "SUB ");
                        }
			else if(t->ins[i].instype == MArwi)
                        {
                                strcat(code, "MUL ");
                        }
			else if(t->ins[i].instype == LSLArw)
                        {
                                strcat(code, "LSL ");
                        }
			else if(t->ins[i].instype == LSRArw)
                        {
                                strcat(code, "LSR ");
                        }
			strcat(code, t->ins[i].op1);
			strcat(code, ", ");
			strcat(code, t->ins[i].op1);
			strcat(code, ", ");
			strcat(code, t->ins[i].op3);
		}
		else if(t->ins[i].instype == SBRCall || t->ins[i].instype == LABELCall)
		{
			if(t->ins[i].instype == SBRCall)
			{
				strcat(code, "STR X0, [SP, #-8]!\nSTR X1, [SP, #-8]!\nSTR X2, [SP, #-8]!\nSTR X3, [SP, #-8]!\nSTR X4, [SP, #-8]!\nSTR X5, [SP, #-8]!\nSTR X6, [SP, #-8]!\nSTR X7, [SP, #-8]!\nSTR X8, [SP, #-8]!\nBL ");
				d->sbr[t->ins[i].sbrno].name[0] = '_';
				strcat(code, d->sbr[t->ins[i].sbrno].name);
				strcat(code, "\nLDR X8, SP, #8\nLDR X7, SP, #8\nLDR X6, SP, #8\nLDR X5, SP, #8\nLDR X4, SP, #8\nLDR X3, SP, #8\nLDR X2, SP, #8\nLDR X1, SP, #8\nLDR X0, SP, #8\nSTR X11, [SP, #-8]!");
			}
			else if(t->ins[i].instype == LABELCall)
			{
			strcat(code, "B ");
			d->sbr[t->ins[i].sbrno].name[0] = '_';
			strcat(code, d->sbr[t->ins[i].sbrno].name);
			t->ins[i].op1[0] = '_';
			strcat(code, t->ins[i].op1);
			}
		}
		else if(t->ins[i].instype == LABEL)
		{
			d->sbr[t->ins[i].sbrno].name[0] = '_';
                        strcat(code, d->sbr[t->ins[i].sbrno].name);
			t->ins[i].op1[0] = '_';
			strcat(code, t->ins[i].op1);
			strcat(code, " : ");
		}
		else if(t->ins[i].instype == RET)
		{
			strcat(code, "B ");
			strcat(code, "_end" );
			d->sbr[t->ins[i].sbrno].name[0] = '_';
			strcat(code, d->sbr[t->ins[i].sbrno].name);
		}
		else if(t->ins[i].instype == CMP)
		{
			strcat(code, "CMP ");
			strcat(code, t->ins[i].op1);
			strcat(code, ", ");
			strcat(code, t->ins[i].op2);
			strcat(code, "\nB");
			if(strcmp(t->ins[i].op3,"<")==0)
				strcat(code, "LT ");
			if(strcmp(t->ins[i].op3,">")==0)
				strcat(code, "GT ");
			if(strcmp(t->ins[i].op3,"<=")==0)
				strcat(code, "LE ");
			if(strcmp(t->ins[i].op3,">=")==0)
				strcat(code, "GE ");
			if(strcmp(t->ins[i].op3,"==")==0)
				strcat(code, "EQ ");
			if(strcmp(t->ins[i].op3,"!=")==0)
				strcat(code, "NEQ ");
			i++;
			d->sbr[t->ins[i].sbrno].name[0] = '_';
                        strcat(code, d->sbr[t->ins[i].sbrno].name);
			t->ins[i].op1[0] = '_';
                        strcat(code, t->ins[i].op1);
		}
		strcat(code, "\n");
		i++;
	}
}

/****************************************************************/
void copy(S1Data* d)
{
	strcpy(wcpy, d->w);
	lnocpy = d->lno;
}

void end(S1Data* d)
{
	d->wt = Unknown;//dont use direct value;
	c = d->s[d->cur];
	while(!isSpace(c) && !isEOL(c))
	{
		d->cur++;
		d->w[m] = c;
		m++;
		c = d->s[d->cur];
	}

}

void resetword(S1Data* d)
{
	for(int i = ZERO; i < NINTYNINE; i++)
	{
		d->w[i] = EOT;
	}

}

bool chkdiv8(S1Data* d)
{
	if((d->value) %EIGHT == ZERO)
	{
		return true;
	}
	return false;
}
void nextchar(S1Data* d)
{
	d->w[m] = c;
	m++;
	d->cur++;
	c = d->s[d->cur];
}

void nextWord(S1Data* d)
{
	c = d->s[d->cur];
	bool output;
	while(isSpace(c))
	{
		d->cur++;
		c = d->s[d->cur];
	}
	m = ZERO;
	if (isEOT(c))
	{
		d->wt = EndOfText;
		return;
	}
	else if (isEOL(c))
	{
		resetword(d);
		m = ZERO;
		d->w[m] = EOL;
		d->wt = Newline;
		d->lno++;
		d->cur++;
		while(isNewLine(d->s[d->cur]) || isSpace(d->s[d->cur]))
		{
			if(isNewLine(d->s[d->cur]))
				d->lno++;
			d->cur++;
		}
		return;
	}
	else if(isBranch(c))
	{
		resetword(d);
		m = ZERO;
		nextchar(d);
		if(isSpace(c))
                {
                        d->wt = Br;
                        d->cur++;
                }
                else
                {
                        while(!isSpace(c))
                        {
				nextchar(d);
                        }
                        d->wt = Unknown;
                }
	}
	else if(isAdd(c))
	{
		resetword(d);
		m = ZERO;
		output = true;
		nextchar(d);
		if(isSpace(c))
                {
                        d->wt = Add;
                }
		else if(isArrH(c))
		{
			c = d->s[d->cur];
			nextchar(d);
			if(isArrT(c))
			{
				d->w[m++] = d->s[d->cur];
				d->cur++;
				c = d->s[d->cur];
				if(isSpace(c))
                		{
                        		d->wt = PArw;
                		}
				else output = false;
			}
			else output = false;
		}
                if(!output)
                {
                        d->wt = Unknown;
                }
		while(!isSpace(c))
		{
			d->cur++;
			c = d->s[d->cur];
		}
	}
	else if(isSub(c))
	{
		resetword(d);
		m = ZERO;
		output = true;
		nextchar(d);
		if(isSpace(c))
                {
                        d->wt = Sub;
                        d->w[m] = c;
                }
		else if(isArrH(c))
		{
			c = d->s[d->cur];
			nextchar(d);
			if(isArrT(c))
			{
				d->w[m++] = d->s[d->cur];
				d->cur++;
				c = d->s[d->cur];
				if(isSpace(c))
                		{
                        		d->wt = SArw;
                		}
				else output = false;
			}
			else output = false;
		}
                if(!output)
                {
                        d->wt = Unknown;
                }
		while(!isSpace(c))
		{
			d->cur++;
			c = d->s[d->cur];
		}
	}
	else if(isMul(c))
	{
		resetword(d);
		m = ZERO;
		output = true;
		nextchar(d);
		if(isSpace(c))
                {
                        d->wt = Mul;
                        d->w[m] = c;
                }
		else if(isArrH(c))
		{
			c = d->s[d->cur];
			nextchar(d);
			if(isArrT(c))
			{
				d->w[m++] = d->s[d->cur];
				d->cur++;
				c = d->s[d->cur];
				if(isSpace(c))
                		{
                        		d->wt = MArw;
                		}
				else output = false;
			}
			else output = false;
		}
                if(!output)
                {
                        d->wt = Unknown;
                }
		while(!isSpace(c))
		{
			d->cur++;
			c = d->s[d->cur];
		}
	}
	else if(isHash(c))
	{
		resetword(d);
		m = ZERO;
		nextchar(d);
		while(!isSpace(c))
		{
			if(!isNum(c))
			{
				d->wt = Unknown;
				return;
			}
			nextchar(d);
		}
		d->wt = Imm;
	}
	else if(isArrH(c))
	{
		resetword(d);
		m = ZERO;
		nextchar(d);
		if(isArrT(c))
		{
			nextchar(d);
			if(isSpace(c))
			{
				d->wt = Arw;
				return;
			}
			else
			{
				end(d);
			}

		}
		else if(isArrH(c))
		{
			nextchar(d);
			if(isSpace(c))
			{
				d->wt = LSh;
				return;
			}
			else
			{
				if(isArrH(c))
				{
					nextchar(d);
					if(isArrT(c))
					{
						nextchar(d);
						if(isSpace(c))
						{
							d->wt = LShArw;
							return;
						}
						else{end(d);}
					}
					else
					{
						end(d);
					}
				}
				else{end(d);}
			}

		}
		else if(isEqual(c))
		{
			nextchar(d);
			if(isSpace(c))
			{
				d->wt = LE;
				return;
			}else{end(d);}
		}
		else if(isSpace(c))
		{
			d->wt = LT;
			return;
		}
		else
		{
			end(d);
		}
	}
	else if(rArw(c))
	{
		resetword(d);
		m = ZERO;
		nextchar(d);
		if(rArw(c))
		{
			nextchar(d);
			if(isSpace(c))
			{
				d->wt = RSh;
				return;
			}
			else if(isArrH(c))
			{
				nextchar(d);
                        	if(isArrT(c))
				{
					nextchar(d);
					if(isSpace(c))
					{
						d->wt = RShArw;
						return;
					}
					else{end(d);}
				}
				else{end(d);}
			}else{end(d);}
		}
		else if(isEqual(c))
                {
                        nextchar(d);
                        if(isSpace(c))
                        {
                                d->wt = GE;
                                return;
                        }else{end(d);}
                }
                else if(isSpace(c))
                {
                        d->wt = GT;
                        return;
                }
	}
	else if(isEqual(c))
	{
		resetword(d);
		m = ZERO;
		nextchar(d);
		if(isEqual(c))
		{
			nextchar(d);
			if(isSpace(c))
			{
				d->wt = EQ;
				return;
			}else{end(d);};
		}else{end(d);}
	}
	else if(isNot(c))
        {
                resetword(d);
                m = ZERO;
                nextchar(d);
                if(isEqual(c))
                {
                        nextchar(d);
                        if(isSpace(c))
                        {
                                d->wt = NEQ;
                                return;
                        }else{end(d);};
                }else{end(d);}
        }
	else if(isOparen(c))
	{
		resetword(d);
		m = ZERO;
		d->w[m] = oParen;
		if(isSpace(d->s[((d->cur)+1)]))
		{
			d->wt = Oparen;
			d->cur++;
		}
		else
		{
			while(!isSpace(c))
			{
				d->cur++;
				c = d->s[d->cur];
			}
			d->wt = Unknown;
		}
	}
	else if(isCparen(c))
        {
		resetword(d);
                m = ZERO;
		d->w[m] = cParen;
                if(isEOL(d->s[((d->cur)+1)]) || isEOT(d->s[((d->cur)+1)])  ||  isSpace(d->s[((d->cur)+1)]))
                {
                        d->wt = Cparen;
                        d->cur++;
                }
                else
                {
                        while(!isSpace(c) && !isEOL(c))
                        {
                                d->cur++;
                                c = d->s[d->cur];
                        }
                        d->wt = Unknown;
                }
        }
	else if (isColon(c))
	{
		resetword(d);
		m = ZERO; 
		nextchar(d);
		output = true;
		if(Alpha(c))
		{
			nextchar(d);
			while(!isSpace(c) && !isEOL(c))
			{
				if(!AlNum(c))
				{
					output = false;
				}
				nextchar(d);
			}
		}
		else
		{
			output = false;
		}
		if(output)
		{
			d->wt = Label;
		}
		else
		{
			d->wt = Unknown;
		}
	}
	else if (isDollar(c))
        {
		resetword(d);
                m = ZERO;
                nextchar(d);
                output = true;
                if(Alpha(c))
                {
                        nextchar(d);
                        while(!isSpace(c) && !isEOL(c))
                        {
                                if(!AlNum(c))
                                {
                                        output = false;
                                }
                                nextchar(d);
                        }
                }
                else
                {
                        output = false;
                }
                if(output)
                {
                        d->wt = Sbrname;
                }
                else
                {
                        d->wt = Unknown;
                }
		c = d->s[d->cur];
		while(!isSpace(c) && !isEOL(c))
		{
			d->cur++;
			c = d->s[d->cur];
		}
        }
	else if(isr64(c))
	{
		resetword(d);
		m = ZERO;
		int sum = ZERO;
                nextchar(d);
                output = true;
		while(!isSpace(c) && !isEOL(c))
		{
			if(isNum(c))
			{
				sum = sum*TEN + ctod(c);
			}
			else
			{
				output = false;
			}
			nextchar(d);
		}
		if(!reg(sum))
		{
			output = false;
		}
		if(output)
                {
                        d->wt = R64;
                }
                else
                {
                        d->wt = Unknown;
                }
		d->cur++;
	}
	else if(isr32(c))
        {
		resetword(d);
                m = ZERO;
                int sum = ZERO;
                nextchar(d);
                output = true;
                while(!isSpace(c) && !isEOL(c))
                {
                        if(isNum(c))
                        {
                                sum = sum*TEN + ctod(c);
                        }
                        else
                        {
                                output = false;
                        }
			nextchar(d);
                }
                if(!reg(sum))
                {
                        output = false;
                }
                if(output)
                {
                        d->wt = R32;
                }
                else
                {
                        d->wt = Unknown;
                }
                d->cur++;
        }
	else if(isNum(c))
	{
		resetword(d);
		m = ZERO;
		output = true;
		nextchar(d);
		while(!isSpace(c) && !isEOL(c))
		{
			d->w[m] = c;
			m++;
			if(!isNum(c))
			{
				output = false;
			}
			d->cur++;
			c = d->s[d->cur];
		}
		if(output)
                {
                        d->wt = NOP;
                }
                else
                {
                        d->wt = Unknown;
                }
	}
	else if(isM(c))
	{
		resetword(d);
		m = ZERO;
		nextchar(d);
		if(isE(c))
		{
			nextchar(d);
			if(isM(c))
			{
				nextchar(d);
				if(isSpace(c) || isEOL(c))
				{
					d->wt = Mem;
					return;
				}
				else{end(d);}
			}else{end(d);}
		}else{end(d);}
	}
	else if(isR(c))
        {
                resetword(d);
                m = ZERO;
                nextchar(d);
                if(isE(c))
                {
                        nextchar(d);
                        if(isT(c))
                        {
                                nextchar(d);
				if(isU(c))
                        	{
                                	nextchar(d);
					if(isR(c))
                        		{
                                		nextchar(d);
						if(isN(c))
                        			{
                                			nextchar(d);
							while(isSpace(c))
					                {
                        					d->cur++;
							}

                                			if(isEOL(c))
                                			{
                                        			d->wt = Return;
                                        			return;
                                			}else{end(d);}
                        			}else{end(d);}
                			}else{end(d);}
                		}else{end(d);}
                	}else{end(d);}
                }else{end(d);}
        }
	else if(isC(c))
	{
		resetword(d);
		m = ZERO;
		nextchar(d);
		if(isB(c))
		{
			nextchar(d);
			if(isSpace(c) || isEOL(c))
			{
				d->wt = CB;
				return;
			}else{end(d);}
		}else{end(d);}
	}
	else if(isF(c))
	{
		resetword(d);
		m = ZERO;
		nextchar(d);
		if(isP(c))
		{
			nextchar(d);
			if(isSpace(c) || isEOL(c))
			{
				d->wt = FP;
				return;
			}else{end(d);}
		}else{end(d);}
	}
	else
	{
		resetword(d);
		while(!isSpace(c) && !isNewLine(c))
		{
			d->cur++;
			c = d->s[d->cur];
		}
		d->wt=Unknown;
		d->cur++;
	}
}

void validate(S1Data *d, WordType w) 
{
	if (d -> wt == w)
	{
		nextWord(d);
		return;
	}
	else
	{
		printf("\nFAILED\nError on line : %d near %s\n", d->lno, d->w);
		exit(0);
	}
  // throw error
}

bool chk(S1Data *d, WordType w)
{
	if (d -> wt == w) { return true; }
	else { return false; }
}

void error(S1Data *d)
{
	printf("\nFAILED\nError on line : %d near %s\n", d->lno, d->w);
	exit(0);
}

void last64(S1Data* d, Translate* t, Tokeep* k)
{
	nextWord(d);
	strcpy(k->op3, d->w);
	if(chk(d, R64))
	{
		nextWord(d);
		validate(d, Newline);
	}
	else if(chk(d, Imm))
	{
		nextWord(d);
		validate(d, Newline);
	}
	else
	{
		error(d);
	}
}

void last32(S1Data* d, Translate* t, Tokeep* k)
{
        nextWord(d);
	strcpy(k->op3, d->w);
        if(chk(d, R32))
        {
                nextWord(d);
                validate(d, Newline);
        }
        else if(chk(d, Imm))
        {
                nextWord(d);
                validate(d, Newline);
        }
        else
        {
                error(d);
        }

}

void forload(S1Data *d, Translate *t, Tokeep *k)
{
	nextWord(d);
	strcpy(k->op1, d->w);
	validate(d, R64);
	if(chkdiv8(d))
	{
		strcpy(k->op2, d->w);
		validate(d, Imm);
	}
	else{error(d);}
	validate(d, Newline);
}

void validStarting(S1Data *d, Data2 *m, Translate *t, Tokeep *k)
{
	nextWord(d);
	validate(d, Oparen);
	copy(d);
	k->instype = START;
	strcpy(k->op1, d->w);
	usedsbr(d, m);
	validate(d, Sbrname);
	validate(d, Newline);
	addins(t, k);
}

void validSbrStarting(S1Data *d, Data2 *m, Translate *t, Tokeep *k)
{
	validate(d, Oparen);
	copy(d);
	declaresbr(d, m);
	k->instype = SBRSTART;
	strcpy(k->op1, d->w);
	sbrno = searchsbr(d, m);
	validate(d, Sbrname);
	strcpy(k->op2, d->w);
	validate(d, NOP);
	validate(d, Newline);
	sbrgoing =true;
	addins(t, k);
}

void validSbrEnding(S1Data *d, Data2 *m, Translate *t, Tokeep *k)
{
	if(sbrgoing)
	{
		validate(d, Cparen);
		validate(d, Newline);
		sbrgoing = false;
		chkalllabel(m);
		resetlabel(m);
		resettokeep(k);
		k->instype = SBREND;
	}
	else
	{
		error(d);
	}
	addins(t, k);
}

void validInstruction(S1Data *d, Data2 *m, Translate *t, Tokeep *k)
{
	resettokeep(k);
	if(chk(d, Mem))
	{
		k->instype = STR;
		nextWord(d);
		strcpy(k->op1, d->w);
		validate(d, R64);
		if(chkdiv8(d))
		{
			strcpy(k->op2, d->w);
			validate(d, Imm);
		}
		else{printf("not divisible by 8");error(d);}
		validate(d, Arw);
		if(chk(d, Imm))
		{
			strcpy(k->op3, d->w);
			nextWord(d);
			validate(d, Newline);
		}
		else if(chk(d, R64))
		{
			strcpy(k->op3, d->w);
			nextWord(d);
			validate(d, Newline);
		}
		else if(chk(d, R32))
		{
			strcpy(k->op3, d->w);
			nextWord(d);
			validate(d, Newline);
		}
		else
		{
			error(d);
		}
		addins(t, k);

	}
	else if(chk(d, R64))
	{
		strcpy(k->op1, d->w);
		nextWord(d);
		if(chk(d, Arw))
		{
			nextWord(d);
			if(chk(d, Imm))
			{
				strcpy(k->op2, d->w);
				k->instype = MOV;
				nextWord(d);
				validate(d, Newline);
			}
			else if(chk(d, R64))
			{
				strcpy(k->op2, d->w);
				nextWord(d);
				if(chk(d, Add))
				{
					k->instype = ADD;
					last64(d, t, k);
				}
				else if(chk(d, Sub))
				{
					k->instype = SUB;
					last64(d, t, k);
				}
				else if(chk(d, Mul))
				{
					k->instype = MUL;
					last64(d, t, k);
				}
				else if(chk(d, LSh))
				{
					k->instype = LSL;
					last64(d, t, k);
				}
				else if(chk(d, RSh))
				{
					k->instype = LSR;
					last64(d, t, k);
				}
				else
				{
					k->instype = MOV ;
					validate(d, Newline);
				}
			}
		}
		else if(chk(d, Mem))
		{
			k->instype = LOAD;
			forload(d, t, k);
		} 
		else if(chk(d, PArw))
		{
			k->instype = PArwi;
			last64(d, t, k);
		}
		else if(chk(d, SArw))
		{
			k->instype = SArwi;
			last64(d, t, k);
		}
		else if(chk(d, MArw))
		{
			k->instype = MArwi;
			last64(d, t, k);
		}
		else if(chk(d, LShArw))
		{
			k->instype = LSLArw;
			last64(d, t, k);
		}
		else if(chk(d, RShArw))
		{
			k->instype = LSRArw;
			last64(d, t, k);
		}
		else
		{
			error(d);
		}
		addins(t, k);
	}
	else if(chk(d, R32))
	{
		strcpy(k->op1, d->w);
                nextWord(d);
                if(chk(d, Arw))
                {
                        nextWord(d);
			strcpy(k->op2, d->w);
                        if(chk(d, Imm))
                        {
                                nextWord(d);
                                validate(d, Newline);
                        }
                        else if(chk(d, R32))
                        {
                                nextWord(d);
				if(chk(d, Add))
                                {
					k->instype = ADD;
                                        last32(d, t, k);
                                }
                                else if(chk(d, Sub))
                                {
					k->instype = SUB;
                                        last32(d, t, k);
                                }
                                else if(chk(d, Mul))
                                {
					k->instype = MUL;
                                        last32(d, t, k);
                                }
                                else if(chk(d, LSh))
                                {
					k->instype = LSL;
                                        last32(d, t, k);
                                }
                                else if(chk(d, RSh))
                                {
					k->instype = LSR;
                                        last32(d, t, k);
                                }
                                else 
				{
					k->instype =MOV ;
					validate(d, Newline);
				}
                        }
                }
		else if(chk(d, Mem))
		{
			k->instype = LOAD;
			forload(d, t, k);
		}
                else if(chk(d, PArw))
                {
			k->instype = PArwi;
                        last32(d, t, k);
                }
                else if(chk(d, SArw))
                {
			k->instype = SArwi;
                        last32(d, t, k);
                }
                else if(chk(d, MArw))
                {
			k->instype = MArwi;
                        last32(d, t, k);
                }
                else if(chk(d, LShArw))
                {
			k->instype = LSLArw;
                        last32(d, t, k);
                }
                else if(chk(d, RShArw))
                {
			k->instype = LSRArw;
                        last32(d, t, k);
                }
                else
                {
                        error(d);
                }
		addins(t, k);
	}
	else if(chk(d, Label))
	{
		copy(d);
		declarelabel(d, m);
		strcpy(k->op1, d->w);
		k->instype = LABEL;
		nextWord(d);
		addins(t, k);
		if(!d->label)
		{
			resettokeep(k);
			d->label = true;
			validInstruction(d, m, t, k);
			d->label = false;
		}
		else
		{
			error(d);
		}
	}
	else if(chk(d, Br))
	{
		nextWord(d);
		if(chk(d, Label))
		{
			strcpy(k->op1, d->w);
			k->instype = LABELCall;
			copy(d);
			usedlabel(d, m);
			nextWord(d);
			validate(d, Newline);
		}
		else if(chk(d, Sbrname))
		{
			strcpy(k->op1, d->w);
			k->instype = SBRCall;
			copy(d);
			usedsbr(d, m);
			nextWord(d);
			validate(d, Newline);
		}
		else
		{
			error(d);
		}
		addins(t, k);
	}
	else if(chk(d, Return))
	{
		k->instype = RET;
		nextWord(d);
                validate(d, Newline);
		addins(t, k);
	}
	else if(chk(d, CB))
	{
		k->instype = CMP;
		nextWord(d);
		if(chk(d, R64))
		{
			strcpy(k->op1, d->w);
			nextWord(d);
			if(chk(d, LT) || chk(d, LE) || chk(d, GT) || chk(d, GE) || chk(d, EQ) || chk(d, NEQ))
			{
				strcpy(k->op3, d->w);
				nextWord(d);
				strcpy(k->op2, d->w);
				validate(d, R64);
				addins(t, k);
				k->instype = CB;
				strcpy(k->op1, d->w);
			copy(d);
			usedlabel(d, m);
				validate(d, Label);
				validate(d, Newline);
			}
			addins(t, k);
		}
		else if(chk(d, R32))
		{
			strcpy(k->op1, d->w);
                        nextWord(d);
                        if(chk(d, LT) || chk(d, LE) || chk(d, GT) || chk(d, GE) || chk(d, EQ) || chk(d, NEQ))
                        {
                                strcpy(k->op3, d->w);
                                nextWord(d);
                                strcpy(k->op2, d->w);
                                validate(d, R32);
                                addins(t, k);
                                k->instype = CB;
                                strcpy(k->op1, d->w);
			copy(d);
			usedlabel(d, m);
                                validate(d, Label);
                                validate(d, Newline);
                        }
                        addins(t, k);
		}
		else
		{
			error(d);
		}
	}
	else
	{
		error(d);
	}
}

void validInstructions(S1Data *d, Data2 *m, Translate *t, Tokeep *k)
{
	if(!chk(d, Cparen))
	{
		validInstruction(d, m, t, k);
		validInstructions(d, m, t, k);
	}
}

void validSubroutines(S1Data *d, Data2 *m, Translate *t, Tokeep *k)
{
	if(chk(d, Oparen))
	{
		validSbrStarting(d, m, t, k);
		validInstructions(d, m, t, k);
		validSbrEnding(d, m, t, k);
		validSubroutines(d, m, t, k);
	}
}

void validEnding(S1Data *d, Data2 *m, Translate *t, Tokeep *k)
{
	resettokeep(k);
	k->instype = END;
	addins(t, k);
	chkallsbr(m);
	validate(d, Cparen);
}

void chkSyntax(S1Data *d, Data2 *m, Translate *t, Tokeep *k)
{
	validStarting(d, m, t, k);
	validSubroutines(d, m, t, k);
	validEnding(d, m, t, k);
	printf("\nSUCCESS\n");
}

char* readFile(const char* filename) 
{ 
	FILE* f = fopen(filename, "r"); 
	if (!f) 
	{ 
		perror("File open failed"); 
		exit(1); 
	} 
	fseek(f, 0, SEEK_END); 
	long size = ftell(f); 
	rewind(f); 
	char* buffer = malloc(size + 1); 
	if (!buffer) 
	{ 
		perror("malloc failed"); 
		exit(1); 
	} 
	fread(buffer, 1, size, f); 
	buffer[size] = '\0'; 
	// null terminate fclose(f); return buffer; 
}

int main( int argc, char *argv[])
{
	if(argc < 2)
	{
		printf("File is not given in the argument\n");
		exit(0);
	}
	S1Data d;

	d.s = readFile(argv[1]);

//	strcpy(d.s, input);
//	d.s = "( $swami  \n ( $sbe 2\n X1 <- #0 \n :label1 CB X2 == X3 :label \n return\nmem X2 #8 <- X3 \n :label X4 -<- X5 \nb :itscp\n X12 *<- X1 \n :itscp W12 <- W3 - W2 \n W32 <<<- W2 \n return\n ) \n  ( $swami 0 \n :label b :label \n b $swami \n ) \n )";//data
	

//	d.s = "( $addn \n ( $addn 2\n X1 <- #0 \n X0 <- #10 \n X3 <- #0 \n :add CB X0 == X3 :addno \n X1 +<- X0 \n X0 -<- #1 \n b :add \n :addno X0 <- X1 \n return\n ) \n )";

	d.cur = 0;
	d.wt = Unknown;
	d.lno = 1;
	d.label = false;
	sbrgoing = false;
	Data2 d2;
	d2.sbrcnt = 0;
	d2.labelcnt = 0;
	Translate t;
	t.inscnt = 0;
	Tokeep k;
	sbrno = 0;
	chkSyntax(&d, &d2, &t, &k);
//	printtranslate(&t, &d2);
	translateins(&t, &d2);
	printf("\n%s", code);	
}
