#include"main.h"

int K_lock(void) {
	Kl a = { 0 };
	puts("请输入明文：");
	a.mwen = Kuo();
	if (a.mwen == NULL) {
		return -1;
	}
	char* old = a.mwen;
	a.mwen = Alpha(a.mwen);
	free(old);
	old = NULL;
	if (a.mwen == NULL || a.mwen[0] == '\0') {
		Cleanup(&a);
		return -1;
	}
	puts("请输入移动数字（1-26）：");
	while (scanf("%d", &a.key) != 1 || a.key <= 0) {
		fprintf(stderr, "输入错误, 请重新输入\n");
		while (getchar() != '\n' && !feof(stdin));
		continue;
	}
	a.key %= 26;
	a.miw = Lock(a.mwen, a.key);
	if (a.miw == NULL) {
		Cleanup(&a);
		return -1;
	}
	printf("密文为：%s\n", a.miw);
	Cleanup(&a);
	return 0;
}

char* Alpha(char* ptr) {
	if (ptr == NULL) return NULL;
	int len = strlen(ptr);
	int l = len + 1;
	char* temp = (char*)malloc(l * sizeof(char));
	if (temp == NULL) {
		fprintf(stderr, "过滤函数内存分配失败\n");
		return NULL;
	}
	int count = 0;
	for (int i = 0; ptr[i] != '\0'; i++) {
		char c = ptr[i];
		if (isalpha(c)) {
			temp[count++] = tolower(c);
		}
	}
	temp[count] = '\0';
	int l2 = count + 1;
	char* final = (char*)realloc(temp, l2 * sizeof(char));
	if (final != NULL) {
		temp = final;
	}
	if (count == 0) {
		free(temp);
		temp = NULL;
	}
	return temp;
}

char* Lock(char* s, int c) {
	if (s == NULL)return NULL;
	int len = strlen(s);
	int l = len + 1;
	char* temp = (char*)malloc(l * sizeof(char));
	if (temp == NULL) {
		fprintf(stderr, "Lock加密函数内存分配失败\n");
		return NULL;
	}
	for (int i = 0; i < len; i++) {
		temp[i] = (s[i] - 'a' + c) % 26 + 'a';
	}
	temp[len] = '\0';

	return temp;
}
void Cleanup(Kl* c) {
	if (c == NULL)return;
	if (c->mwen != NULL) {
		free(c->mwen);
		c->mwen = NULL;
	}
	if (c->miw != NULL) {
		free((c)->miw);
		(c)->miw = NULL;
	}
}