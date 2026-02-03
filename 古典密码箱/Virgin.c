#include"main.h"

int V_break(void) {
	Vi a = { 0 };
	puts("请输入密文:");
	a.ciphere = Kuo();
	if (a.ciphere == NULL) {
		fprintf(stderr, "密文读取内存分配失败\n");
		return -1;
	}
	char* old = a.ciphere;
	a.ciphere = Alpha(a.ciphere);
	free(old);
	old = NULL;
	if (a.ciphere == NULL || a.ciphere[0] == '\0') {
		fprintf(stderr, "无可用密文\n");
		CLeanup(&a);
		return -1;
	}
	a.key_len = Kaxs(a.ciphere);
	if (a.key_len <= 0) {
		fprintf(stderr, "密钥长度破解失败\n");
		CLeanup(&a);
		return -1;
	}
	a.crack = Crack(a.ciphere, a.key_len);
	if (a.crack == NULL) {
		fprintf(stderr, "密文破解失败\n");
		CLeanup(&a);
		return -1;
	}
	puts("明文推测为：");
	int l = strlen(a.ciphere);
	int len = (l + a.key_len - 1) / a.key_len;
	for (int i = 0; i < len; i++) {
		for (int j = 0; j < a.key_len; j++) {
			if (a.crack[j][i] == '\0')continue;
			printf("%c", a.crack[j][i]);
		}
	}
	printf("\n");
	CLeanup(&a);
	return 0;
}

char** Crack(char* s, int n) {
	if (s == NULL || s[0] == '\0' || n <= 0)return NULL;
	char** group = Part(s, n);
	int len = n + 1;
	if (group == NULL) {
		return NULL;
	}
	double** sta = (double**)calloc(25, sizeof(double*));
	if (sta == NULL) {
		fprintf(stderr, "Crack(): 统计数组一级内存分配失败\n");
		for (int i = 0; i < n; i++) {
			free(group[i]); group[i] = NULL;
		}
		free(group); group = NULL;
		return NULL;
	}
	for (int i = 0; i < 25; i++) {
		sta[i] = (double*)calloc(2, sizeof(double));
		if (sta[i] == NULL) {
			fprintf(stderr, "Crack(): 统计数组二级内存分配失败\n");
			for (int j = 0; j < i; j++) {
				free(sta[j]);
				sta[j] = NULL;
			}
			free(sta);
			sta = NULL;
			for (int i = 0; i < n; i++) {
				free(group[i]); group[i] = NULL;
			}
			free(group); group = NULL;
			return NULL;
		}
	}
	char* key = (char*)malloc(len * sizeof(char));
	if (key == NULL) {
		fprintf(stderr, "密钥推测内存分配失败\n");
		for (int i = 0; i < n; i++) {
			free(group[i]); group[i] = NULL;
		}
		free(group); group = NULL;
		for (int i = 0; i < 25; i++) {
			free(sta[i]); sta[i] = NULL;
		}
		free(sta); sta = NULL;
		return NULL;
	}
	for (int i = 0; i < n; i++) {
		char c = group[i][0];
		char** ptr = Unlock(group[i]);
		for (int j = 0; j < 25; j++) {
			sta[j][0] = Kf(ptr[j]);
			sta[j][1] = j;
		}
		qsort(sta, 25, sizeof(sta[0]), cmp_double);
		strcpy(group[i], ptr[(int)sta[0][1]]);
		char o = group[i][0];
		key[i] = (c - o + 26) % 26 + 'a';
		for (int j = 0; j < 25; j++) {
			free(ptr[j]); ptr[j] = NULL;
		}
		free(ptr); ptr = NULL;
	}
	key[n] = '\0';
	printf("密钥推测为：%s\n", key);
	for (int i = 0; i < 25; i++) {
		free(sta[i]); sta[i] = NULL;
	}
	free(key); key = NULL;
	free(sta); sta = NULL;
	return group;
}

int cmp_double(const void* a, const void* b) {
	const double* A = *(const double**)a;
	const double* B = *(const double**)b;
	if (A[0] > B[0]) return 1;
	if (A[0] < B[0]) return -1;
	return 0;
}

void CLeanup(Vi* a) {
	if (a == NULL)return;
	if (a->ciphere != NULL) {
		free(a->ciphere);
		a->ciphere = NULL;
	}
	if (a->crack != NULL) {
		for (int i = 0; i < a->key_len; i++) {
			free(a->crack[i]); a->crack[i] = NULL;
		}
		free(a->crack);
		a->crack = NULL;
	}
}