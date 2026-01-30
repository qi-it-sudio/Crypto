#include"main.h"
#include<crtdbg.h>

static void Menu(void) {
	puts("-------------菜单--------------");
	puts("1.凯撒加密");
	puts("2.凯撒解密");
	puts("3.维吉尼亚加密");
	puts("4.卡希斯基实验");
	puts("5.维吉尼亚解密");
	puts("-------------------------------");
}

int main(void) {
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF | _CRTDBG_CHECK_ALWAYS_DF);
	_CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
	_CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDOUT);

	while (1) {
		char choice;
		Menu();
		puts("请选择其中项目(q退出程序)");
		while (scanf("%c", &choice) != 1) {
			puts("请选择菜单对应选项");
			while ((getchar()) != '\n' && !feof(stdin));
			continue;
		}
		while ((getchar()) != '\n' && !feof(stdin));
		if (tolower(choice) == 'q') {
			puts("感谢您的使用");
			break;
		}
		int num = choice - '0';
		if (num < 1 || num > 5) {
			puts("请输入菜单对应选项");
			continue;
		}
		int ret = 0;
		switch (num) {
		case 1:
			ret = K_lock();break;
		case 2:
			ret = K_break(); break;
		case 3:
			ret = V_lock(); break;
		case 4:
			ret = Ka_key();break;
		case 5:
			ret = V_break(); break;
		default:
			puts("选项错误"); continue;
		}
		if (ret != 0) {
			fprintf(stderr, "【%d】号功能执行失败\n", num);
			continue;
		}
		while ((getchar()) != '\n' && !feof(stdin));
	}
	return 0;
}

char* Kuo(void) {
	int i = 0;
	int origin = 16;
	char c;
	char* ptr = (char*)malloc(origin * sizeof(char));
	if (ptr == NULL) {
		fprintf(stderr, "内存分配失败\n");
		return NULL;
	}
	while ((c = getchar()) != '\n' && !feof(stdin)) {
		if (i + 1 >= origin) {
			origin *= 2;
			char* temp = (char*)realloc(ptr, origin * sizeof(char));
			if (temp == NULL) {
				fprintf(stderr, "内存不足，分配失败\n");
				free(ptr);
				ptr = NULL;
				return NULL;
			}
			ptr = temp;
		}
		ptr[i++] = c;
	}
	ptr[i] = '\0';
	int j = i + 1;
	char* final_ptr = (char*)realloc(ptr, j * sizeof(char));
	if (final_ptr != NULL) {
		ptr = final_ptr;
	}
	return ptr;
}