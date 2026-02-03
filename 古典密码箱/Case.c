#include"main.h"

const double f[26] = {
	   8.167, 1.492, 2.782, 4.253, 12.702,
	   2.228, 2.015, 6.094, 6.966, 0.153,
	   0.772, 4.025, 2.406, 6.749, 7.507,
	   1.929, 0.095, 5.987, 6.327, 9.056,
	   2.758, 0.978, 2.360, 0.150, 1.974, 0.074
};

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
	a.sta = (double*)calloc(25, sizeof(double));
	if (a.sta == NULL) {
		fprintf(stderr, "统计数组内存分配失败\n");
		Clean(&a);
		return -1;
	}
	for (int i = 0; i < 25; i++) {
		a.sta[i] = Kf(a.result[i]);
	}
	ChiResult result[25] = { 0 };
	int len = strlen(a.result[0]) + 1;
	for (int i = 0; i < 25; i++) {
		result[i].chi = a.sta[i];
		result[i].goal = (char*)malloc(len * sizeof(char));
		if (result[i].goal == NULL) {
			fprintf(stderr, "明文排序内存分配失败\n");
			Clean(&a);
			return -1;
		}
		strcpy(result[i].goal, a.result[i]);
	}
	qsort(result, 25, sizeof(ChiResult), cmp);
	puts("最优结果（卡方最接近英文标准）：");
	printf("%s\n", result[0].goal);
	puts("所有结果：");
	for (int i = 1; i < 25; i++) {
		printf("%s\n", result[i].goal);
	}
	for (int i = 0; i < 25; i++) {
		free(result[i].goal);
		result[i].goal = NULL;
	}
	Clean(&a);
	return 0;
}

int cmp(const void* a, const void* b) {
	const ChiResult *A = (const ChiResult*)a;
	const ChiResult *B = (const ChiResult*)b;
	if (A->chi > B->chi) {
		return 1;
	}
	else if (A->chi < B->chi) {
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

double Kf(char* s) {
	int fre[26] = { 0 };
	double mid = 0.0;
	int len = strlen(s);
	for (int i = 0; i < len; i++) {
		char c = s[i];
		if (c >= 'a' && c <= 'z') {
			fre[c - 'a']++;
		}
	}
	for (int i = 0; i < 26; i++) {
		double real = fre[i] + 1;
		double threo = (f[i] * (double)len) / 100.0 + 1.0;
		double diff = real - threo;
		mid += (diff * diff) / threo;
	}
	return mid;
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