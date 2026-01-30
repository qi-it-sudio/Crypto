#ifndef CASER_H
#define CASER_H

typedef struct {
	char* mwen;
	int key;
	char* miw;
}Kl;

typedef struct {
	char* cip;
	double** sta;
	char** result;
}Ku;

int K_lock(void);
char* Lock(char* s, int c);
void Cleanup(Kl* c);

int K_break(void);
char** Unlock(char* s);
void Clean(Ku* a);

#endif