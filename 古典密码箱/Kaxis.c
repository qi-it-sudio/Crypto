#include"main.h"

int Ka_key(void) {
	Ka a = { 0 };
	puts("请输入密文:");
	a.cip = Kuo();
	if (a.cip == NULL) {
		fprintf(stderr, "密文读取内存分配失败\n");
		return -1;
	}
	char* old = a.cip;
	a.cip = Alpha(a.cip);
	free(old);
	old = NULL;
	if (a.cip == NULL || a.cip[0] == '\0') {
		fprintf(stderr, "无可用有效密文\n");
		CleanuP(&a);
		return -1;
	}
	a.key = Kaxs(a.cip);
	if (a.key <= 0) {
		fprintf(stderr, "卡希斯基破解密钥长度失败\n");
		CleanuP(&a);
		return -1;
	}
	printf("密钥最优长度为:%d\n", a.key);
	CleanuP(&a);
	return 0;
}

int Kaxs(char* s) {
	int len = 6;
	int text_len = strlen(s);
	if (text_len < 16) {
		fprintf(stderr, "密文太短，无效密文\n");
		return -1;
	}
	int statics[20] = { 0 };
	int stat_sta = 0;
	int gcd[20] = { 0 };
	int gc[20] = { 0 };
	int stat_gcd = 0;
	int gcd_cnt = 0;
	double fre[20] = { 0.0 };
	for (int i = len; i >= 4; i--) {
		if (text_len < 2 * i)continue;
		int n = i - 1;
		for (int j = 0; j < text_len - i; j++) {
			char* repeat = (char*)malloc(i * sizeof(char));
			if (repeat == NULL) {
				return -1;
			}
			strncpy(repeat, s + j, n);
			repeat[n] = '\0';
			for (int k = j + n; k < text_len - n; k++) {
				if (strncmp(repeat, s + k, n) == 0) {
					if (stat_sta < 20) {
						statics[stat_sta++] = k - j;
					}
				}
			}
			free(repeat);
			repeat = NULL;
		}
	}
	if (stat_sta < 2)return -1;
	for (int j = 1; j < stat_sta; j++) {
		int g = GCD(statics[j], statics[j - 1]);
		if (g >= 2 && gcd_cnt < 20) {
			gc[gcd_cnt++] = g;
		}
	}
	for (int j = 0; j < gcd_cnt; j++) {
		int g = gc[j];
		int flag = 0;
		for (int k = 0; k < j; k++) {
			if (gc[k] == g) {
				flag = 1;
				break;
			}
		}
		if (!flag && g >= 2) {
			gcd[stat_gcd++] = g;
		}
	}
	if (stat_gcd == 0)return -1;
	int best_k = -1;
	double min_diff = 1.0;
	for (int j = 0; j < stat_gcd; j++) {
		int k = gcd[j];
		double ic = IC(s, k);
		if (ic < 0)continue;
		fre[j] = ic;
		double diff = fabs(fre[j] - 0.0667);
		if (diff < min_diff) {
			min_diff = diff;
			best_k = k;
		}
		if (diff < 0.02)return k;
	}
	return best_k > 1 ? best_k : -1;
}

double IC(char* s, int n) {
	if (s == NULL || s[0] == '\0' || n <= 1)return -1.0;
	double total = 0.0;
	int idx = 0;
	char** text = Part(s, n);
	if (text == NULL) {
		return -1.0;
	}
	for (int i = 0; i < n; i++) {
		double ic = Ch(text[i]);
		if (ic > 0) {
			total += ic;
			idx++;
		}
	}
	double goal = idx > 0 ? total / idx : -1.0;
	for (int i = 0; i < n; i++) {
		free(text[i]);
		text[i] = NULL;
	}
	free(text);
	text = NULL;

	return goal;
}

char** Part(char* s, int n) {
	if (s == NULL || s[0] == '\0' || n <= 0)return NULL;
	int len = strlen(s);
	int text_len = (len + n - 1) / n;
	char** text = (char**)malloc(n * sizeof(char*));
	if (text == NULL) {
		fprintf(stderr, "密钥推测一级内存分配失败\n");
		return NULL;
	}
	for (int i = 0; i < n; i++) {
		int t_len = text_len + 1;
		text[i] = (char*)malloc(t_len * sizeof(char));
		if (text[i] == NULL) {
			fprintf(stderr, "密钥推测二级内存分配失败\n");
			for (int j = 0; j < i; j++) {
				free(text[j]);
				text[j] = NULL;
			}
			free(text);
			text = NULL;
			return NULL;
		}
		memset(text[i], 0, t_len);
	}
	for (int i = 0; i < n; i++) {
		int p = 0;
		for (int j = i; j < len && p < text_len; j += n, p++) {
			text[i][p] = s[j];
		}
		text[i][p] = '\0';
	}
	return text;
}

int GCD(int a, int b) {
	if (a == 0)return b;
	if (b == 0)return a;
	int temp = a % b;
	while (temp) {
		a = b;
		b = temp;
		temp = a % b;
	}
	return b;
}
void CleanuP(Ka* a) {
	if (a == NULL)return;
	if (a->cip != NULL) {
		free(a->cip);
		a->cip = NULL;
	}
}