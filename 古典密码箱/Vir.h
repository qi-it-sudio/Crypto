#ifndef VIR_H
#define VIR_H

typedef struct {
	char* text;
	char* key;
	char* cipher;
}Vg;

typedef struct {
	char* cip;
	int key;
}Ka;

typedef struct {
	char* ciphere;
	int key_len;
	char** crack;
}Vi;

int V_lock(void);
char* Vig_lock(char* s1, char* s2, int a, int b);
void CleanUp(Vg* a);

int Ka_key(void);
int Kaxs(char* s);
double IC(char* s, int n);
char** Part(char* s, int n);
int GCD(int a, int b);
void CleanuP(Ka* a);

int V_break(void);
char** Crack(char* s, int n);
int cmp_double(const void* a, const void* b);
void CLeanup(Vi* a);

#endif