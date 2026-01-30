#include"main.h"

int K_break(void) {
	Ku a = { 0 };
	puts("请输入密文: ");
	a.cip = Kuo();
	if (a.cip == NULL) {
		fprintf(stderr, "Kuo函数: 密文读取内存创建失败\n");
		return -1;
	}
	char* old = a.cip;
	a.cip = Alpha(a.cip);
	free(old);
	old = NULL;
	if (a.cip == NULL || a.cip[0] == '\0') {
		fprintf(stderr, "无可用密文\n");
		Clean(&a);
		return -1;
	}
	a.result = Unlock(a.cip);
	if (a.result == NULL) {
		fprintf(stderr, "Unlock函数：解密结果内存分配失败\n");
		Clean(&a);
		return -1;
	}
	a.sta = (double**)calloc(25, sizeof(double*));
	if (a.sta == NULL) {
		fprintf(stderr, "统计数组一级内存分配失败\n");
		Clean(&a);
		return -1;
	}
	for (int i = 0; i < 25; i++) {
		a.sta[i] = (double*)calloc(2, sizeof(double));
		if (a.sta[i] == NULL) {
			fprintf(stderr, "统计数组二级内存分配失败\n");
			for (int j = 0; j < i; j++) {
				free(a.sta[j]);
				a.sta[j] = NULL;
			}
			free(a.sta);
			a.sta = NULL;
			Clean(&a);
			return -1;
		}
	}
	for (int i = 0; i < 25; i++) {
		a.sta[i][0] = Ch(a.result[i]);
		a.sta[i][1] = i;
	}
	qsort(a.sta, 25, sizeof(a.sta[0]), cmp);
	puts("最优结果（重合指数最接近英文标准）：");
	printf("%s\n", a.result[(int)a.sta[0][1]]);
	puts("其他结果：");
	for (int i = 1; i < 25; i++) {
		printf("%s\n", a.result[(int)a.sta[i][1]]);
	}
	Clean(&a);
	return 0;
}

int cmp(const void* a, const void* b) {
	const double(*A)[2] = (const double(*)[2])a;
	const double(*B)[2] = (const double(*)[2])b;
	if ((*A)[0] > (*B)[0]) {
		return 1;
	}
	else if ((*A)[0] < (*B)[0]) {
		return -1;
	}
	else {
		return 0;
	}
}

char** Unlock(char* s) {
	if (s == NULL)return NULL;
	int len = strlen(s);
	char** ptr = (char**)malloc(25 * sizeof(char*));
	if (ptr == NULL) {
		fprintf(stderr, "Unlock函数：一级内存分配失败\n");
		return NULL;
	}
	int l = len + 1;
	for (int i = 0; i < 25; i++) {
		ptr[i] = (char*)malloc(l * sizeof(char));
		if (ptr[i] == NULL) {
			fprintf(stderr, "Unlock函数： 二级内存分配失败\n");
			for (int j = 0; j < i; j++) {
				free(ptr[j]);
				ptr[j] = NULL;
			}
			free(ptr);
			ptr = NULL;
			return NULL;
		}
	}
	for (int i = 1; i < 26; i++) {
		for (int j = 0; j < len; j++) {
			ptr[i - 1][j] = (s[j] - 'a' - i + 26) % 26 + 'a';
		}
		ptr[i - 1][len] = '\0';
	}
	return ptr;
}

double Ch(char* s) {
	if (s == NULL || s[0] == '\0')return -1.0;
	int temp[26] = { 0 };
	int len = strlen(s);
	if (len < 2)return -1.0;
	for (int i = 0; i < len; i++) {
		int count = s[i] - 'a';
		temp[count]++;
	}
	long long count = 0;
	for (int i = 0; i < 26; i++) {
		int n = temp[i];
		if (n >= 2) {
			count += (long long)n * (long long)(n - 1);
		}
	}
	double goal = (double)count / (double)((len - 1) * len);
	return fabs(goal - 0.0667);
}

void Clean(Ku* a) {
	if (a == NULL)return;
	if (a->cip != NULL) {
		free(a->cip);
		a->cip = NULL;
	}
	if (a->sta != NULL) {
		for (int i = 0; i < 25; i++) {
			free(a->sta[i]);
			a->sta[i] = NULL;
		}
		free(a->sta);
		a->sta = NULL;
	}
	if (a->result != NULL) {
		for (int i = 0; i < 25; i++) {
			free(a->result[i]);
			a->result[i] = NULL;
		}
		free(a->result);
		a->result = NULL;
	}
}