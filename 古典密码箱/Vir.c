#include"main.h"

int V_lock(void) {
	Vg a = { 0 };
	puts("请输入需要加密的明文:");
	a.text = Kuo();
	if (a.text == NULL) {
		fprintf(stderr, "明文读取内存分配失败\n");
		return -1;
	}
	char* old = a.text;
	a.text = Alpha(a.text);
	free(old);
	old = NULL;
	if (a.text == NULL || a.text[0] == '\0') {
		fprintf(stderr, "无可用字符串（需至少一个字符）\n");
		CleanUp(&a);
		return -1;
	}
	puts("请输入密钥:");
	a.key = Kuo();
	if (a.key == NULL || a.key[0] == '\0') {
		fprintf(stderr, "密钥读取内存分配失败\n");
		CleanUp(&a);
		return -1;
	}
	char* old_key = a.key;
	a.key = Alpha(a.key);
	free(old_key);
	old_key = NULL;
	if (a.key == NULL || a.key[0] == '\0') {
		fprintf(stderr, "无可用密钥（需至少一个字符\n）");
		CleanUp(&a);
		return -1;
	}
	int len1 = strlen(a.text);
	int len2 = strlen(a.key);
	a.cipher = Vig_lock(a.text, a.key, len1, len2);
	if (a.cipher == NULL) {
		CleanUp(&a);
		return -1;
	}
	printf("密文为%s\n", a.cipher);
	CleanUp(&a);
	return 0;
}

char* Vig_lock(char* s1, char* s2, int a, int b) {
	if (a == 0 || b == 0 || s1 == NULL || s2 == NULL) {
		fprintf(stderr, "无可用字符串\n");
		return NULL;
	}
	int j = 0;
	int len = a + 1;
	char* goal = (char*)malloc(len * sizeof(char));
	if (goal == NULL) {
		fprintf(stderr, "加密内存分配失败\n");
		return NULL;
	}
	for (int i = 0; i < a; i++) {
		if (i % b == 0)j = 0;
		goal[i] = (s1[i] - 'a' + s2[j++] - 'a') % 26 + 'a';
	}
	goal[a] = '\0';

	return goal;
}

void CleanUp(Vg* a) {
	if (a == NULL)return;
	if (a->text != NULL) {
		free(a->text);
		a->text = NULL;
	}
	if (a->key != NULL) {
		free(a->key);
		a->key = NULL;
	}
	if (a->cipher != NULL) {
		free(a->cipher);
		a->cipher = NULL;
	}
}