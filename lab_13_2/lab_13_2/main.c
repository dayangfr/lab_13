#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <Windows.h>


#define MAX_LEN_WORD 80
#define MAX_WORDS 20000

char words[MAX_WORDS][MAX_LEN_WORD];
int n = 0;

char a[MAX_WORDS][MAX_LEN_WORD];
char buf[MAX_WORDS][MAX_LEN_WORD];



int isbukva(unsigned char ch) {
	if (isalpha(ch)) return 1;
	if (ch >= 192) return 1;
	return 0;
}


int NextDelim(FILE* fp, char token[]) {
	int ch = getc(fp);
	if (ch == EOF) {
		return 0;
	}
	if (isbukva((unsigned char)ch)) {
		ungetc(ch, fp);
		return 0;
	}
	token[0] = (unsigned char)ch;
	token[1] = '\0';
	return 1;
}


int NextWord(FILE* fp, char token[], int maxLen) {
	int i = 0;
	int ch;
	while (((ch = getc(fp)) != EOF) && (i < maxLen - 1)) {
		if (!isbukva((unsigned char)(ch))) {
			break;
		}
		token[i++] = ch;
	}
	ungetc(ch, fp);
	token[i] = '\0';
	if (i == 0)
		return 0;
	return 1;
}


int LoadWords(char* filename) {
	n = 0;


	FILE* fin = fopen(filename, "rt");
	if (fin == NULL) {
		printf("Файл %s не открылся!\n", filename);
		return 0;
	}

	char token[MAX_LEN_WORD];
	while (!feof(fin)) {
		while (NextDelim(fin, token)) {
		}
		if (NextWord(fin, token, MAX_LEN_WORD)) {
			if (n < MAX_WORDS) {
				strcpy(words[n], token);
				n++;
			}
			else {
				printf("Слов больше, чем элементов в массиве!!\n");
				fclose(fin);
				return 0;
			}
		}
	}
	fclose(fin);
	return 1;
}



void fillArrayStrings() {
	for (int i = 0; i < n; i++) {
		strcpy(a[i], words[i]);
	}
}

int isSorted() {
	for (int i = 0; i < n - 1; i++) {
		if (strcmp(a[i], a[i + 1]) > 0) {
			return 0;
		}
	}
	return 1;
}


int ArraysAreEqual() {
	static int counts_in_words[MAX_WORDS];
	static int counts_in_a[MAX_WORDS];

	for (int i = 0; i < n; i++) {
		counts_in_words[i] = 0;
		counts_in_a[i] = 0;
	}

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (strcmp(words[i], words[j]) == 0) {
				counts_in_words[i]++;
			}
			if (strcmp(words[i], a[j]) == 0) {
				counts_in_a[i]++;
			}
		}
	}

	for (int i = 0; i < n; i++) {
		if (counts_in_words[i] != counts_in_a[i]) {
			return 0;
		}
	}

	return 1;
}


void printFirstWords() {
	printf("Слов в массиве: %d\n", n);
	printf("< ");
	for (int i = 0; i < n && i < 10; i++) {
		printf("%s ", a[i]);
	}
	if (n > 10) {
		printf("... ");
	}
	printf(">\n");
}



void Selection() {
	for (int i = 0; i < n - 1; i++) {

		int iMin = i;
		for (int j = i + 1; j < n; j++) {
			if (strcmp(a[j], a[iMin]) < 0) {
				iMin = j;
			}
		}

		if (i != iMin) {
			char tmp[MAX_LEN_WORD];
			strcpy(tmp, a[i]);
			strcpy(a[i], a[iMin]);
			strcpy(a[iMin], tmp);
		}
	}
}


void Bubble() {
	for (int i = 0; i < n - 1; i++) {
		for (int j = (n - 1); j > i; j--) {
			if (strcmp(a[j - 1], a[j]) > 0) {
				char tmp[MAX_LEN_WORD];
				strcpy(tmp, a[j - 1]);
				strcpy(a[j - 1], a[j]);
				strcpy(a[j], tmp);
			}
		}
	}
}


void Vstavka() {
	for (int pos = 1; pos < n; pos++) {
		char value[MAX_LEN_WORD];
		strcpy(value, a[pos]);

		int i = pos;
		while ((i > 0) && (strcmp(value, a[i - 1]) < 0)) {
			strcpy(a[i], a[i - 1]);
			i--;
		}
		strcpy(a[i], value);
	}
}




void MergeSortRec(int left, int right) {
	if (right - left < 2) {
		return;
	}

	int middle = (left + right) / 2;
	MergeSortRec(left, middle);
	MergeSortRec(middle, right);

	int i = left;
	int j = middle;
	int k = left;
	while (i < middle && j < right) {
		if (strcmp(a[i], a[j]) <= 0) {
			strcpy(buf[k++], a[i++]);
		}
		else {
			strcpy(buf[k++], a[j++]);
		}
	}
	while (i < middle) {
		strcpy(buf[k++], a[i++]);
	}
	while (j < right) {
		strcpy(buf[k++], a[j++]);
	}

	for (k = left; k < right; k++) {
		strcpy(a[k], buf[k]);
	}
}



int CompareStrings(const void* x, const void* y) {
	return strcmp((const char*)x, (const char*)y);
}





#define METHODS 5
#define DICTS 5

char* methodNames[METHODS] = { "Selection", "Bubble", "Insert", "Qsort", "Merge" };


char* suffixes[3] = { "", "a", "b" };


void RunSort(int method) {
	if (method == 0) Selection();
	if (method == 1) Bubble();
	if (method == 2) Vstavka();
	if (method == 3) qsort(a, n, sizeof(a[0]), CompareStrings);
	if (method == 4) MergeSortRec(0, n);
}


double MeasureSort(int method) {
	int repeats = 1;
	while (1) {
		long t1 = clock();
		for (int i = 0; i < repeats; i++) {
			fillArrayStrings();
			RunSort(method);
		}
		long t2 = clock();

		double sec = (t2 - t1) / (double)CLOCKS_PER_SEC;
		if (sec >= 0.5) {
			return sec / repeats;
		}
		repeats = repeats * 2;
	}
}

void runExperiment() {
	char filename[50];
	double times[METHODS][DICTS];

	printf("Ждите...\n\n");

	for (int t = 0; t < 3; t++) {
		printf("Таблица %d (dict0%s.txt ... dict4%s.txt), секунд на одну сортировку\n",
			t + 1, suffixes[t], suffixes[t]);

		for (int d = 0; d < DICTS; d++) {
			sprintf(filename, "dict%d%s.txt", d, suffixes[t]);

			if (!LoadWords(filename)) {
				for (int m = 0; m < METHODS; m++) {
					times[m][d] = -1;
				}
				continue;
			}

			for (int m = 0; m < METHODS; m++) {
				times[m][d] = MeasureSort(m);

				fillArrayStrings();
				RunSort(m);
				if (!isSorted() || !ArraysAreEqual()) {
					printf("ОШИБКА: %s неправильно отсортировал %s!!!\n", methodNames[m], filename);
				}
			}
		}

		printf("%-10s %14s %14s %14s %14s %14s\n", "", "dict0", "dict1", "dict2", "dict3", "dict4");
		for (int m = 0; m < METHODS; m++) {
			printf("%-10s", methodNames[m]);
			for (int d = 0; d < DICTS; d++) {
				if (times[m][d] < 0) {
					printf(" %14s", "-");
				}
				else {
					printf(" %14.9f", times[m][d]);
				}
			}
			printf("\n");
		}
		printf("\n");
	}

	n = 0;
	printf("Готово. Загрузите словарь заново (пункт 1).\n");
}


void sortOnce(int method) {
	if (n == 0) {
		printf("Сначала загрузите словарь (пункт 1)\n");
		return;
	}

	fillArrayStrings();

	long t1 = clock();
	RunSort(method);
	long t2 = clock();

	printf("Метод %s, время одной сортировки: %.6f сек\n",
		methodNames[method], (t2 - t1) / (double)CLOCKS_PER_SEC);

	if (isSorted() && ArraysAreEqual()) {
		printf("Массив отсортирован правильно\n");
	}
	else {
		printf("ОШИБКА: массив отсортирован неправильно!!!\n");
	}
	printFirstWords();
}


void main() {
#ifdef _WIN32
	SetConsoleOutputCP(65001);
#endif
	int item;
	do {
		printf("\n------------------------------\n");
		printf("Выберите нужную вам операцию:\n");
		printf("1: Загрузить словарь из файла\n");
		printf("2: Показать первые 10 слов массива\n");
		printf("3: Сортировка выбором (Selection)\n");
		printf("4: Сортировка пузырьком (Bubble)\n");
		printf("5: Сортировка вставками (Insert)\n");
		printf("6: Быстрая сортировка qsort (Qsort)\n");
		printf("7: Сортировка слиянием (Merge)\n");
		printf("8: Полный эксперимент (3 таблицы времени)\n");
		printf("0: Выйти из программы\n");

		if (scanf("%d", &item) != 1) {
			break;
		}

		switch (item) {
		case 1:
		{
			char filename[100];
			printf("Имя файла словаря (например dict2.txt): ");
			scanf("%99s", filename);
			if (LoadWords(filename)) {
				fillArrayStrings();
				printFirstWords();
			}
			break;
		}

		case 2:
			printFirstWords();
			break;

		case 3:
			sortOnce(0);
			break;

		case 4:
			sortOnce(1);
			break;

		case 5:
			sortOnce(2);
			break;

		case 6:
			sortOnce(3);
			break;

		case 7:
			sortOnce(4);
			break;

		case 8:
			runExperiment();
			break;
		}

	} while (item != 0);
}