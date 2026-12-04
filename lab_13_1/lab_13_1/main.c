
#include <stdio.h>
#include <stdlib.h>
#define _CRT_SECURE_NO_WARNINGS
#ifdef _WIN32
#include <Windows.h>
#endif




#define STACK_MAX 100

struct Stack {
	char stack[STACK_MAX];
	int top;
};

struct Stack* CreateStack() {
	struct Stack* st = (struct Stack*)malloc(sizeof(struct Stack));
	st->top = 0;

	return st;
}

void DestroyStack(struct Stack* st) {
	free(st);
}

void Push(struct Stack* st, char value) {
	if (st->top == STACK_MAX) {
		return; 
	}
	st->stack[st->top++] = value;
}

char Pop(struct Stack* st) {
	if (st->top == 0) {
		return '#'; 
	}
	return st->stack[--st->top];
}

int IsEmpty(struct Stack* st) {
	return st->top == 0;
}



struct Node {
	char data;
	struct Node* next;
};

struct Queue {
	struct Node* first;
	struct Node* last;
};

struct Queue* CreateQueue() {
	struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
	q->first = NULL;
	q->last = NULL;

	return q;
}

void ClearQueue(struct Queue* q) {
	while (q->first != NULL) {
		struct Node* delNode = q->first;
		q->first = q->first->next;
		free(delNode);
	}
	q->last = NULL;
}

void DestroyQueue(struct Queue* q) {
	ClearQueue(q);
	free(q);
}

int EmptyQueue(struct Queue* q) {
	return q->first == NULL;
}

void Enqueue(struct Queue* q, char value) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

	newNode->data = value;
	newNode->next = NULL;

	if (q->last == NULL) {
		q->first = newNode;
		q->last = newNode;
	}
	else {
		q->last->next = newNode;
		q->last = newNode;
	}
}

char Dequeue(struct Queue* q) {
	if (q->first == NULL) {
		return '#'; 
	}

	char value = q->first->data;
	struct Node* delNode = q->first;

	q->first = q->first->next;
	free(delNode);

	if (q->first == NULL) {
		q->last = NULL;
	}

	return value;
}



int IsPair(char open, char close) {
	return (open == '(' && close == ')') ||
		(open == '[' && close == ']') ||
		(open == '{' && close == '}');
}


int CheckBrackets(char* text) {
	struct Stack* st = CreateStack();
	int result = 1;

	for (int i = 0; text[i] != '\0'; i++) {
		char ch = text[i];

		if (ch == '(' || ch == '[' || ch == '{') {
			Push(st, ch);
		}
		else if (ch == ')' || ch == ']' || ch == '}') {
		
			if (IsEmpty(st)) {
				result = 0;
				break;
			}
			
			char open = Pop(st);
			if (!IsPair(open, ch)) {
				result = 0;
				break;
			}
		}
	}


	if (!IsEmpty(st)) {
		result = 0;
	}

	DestroyStack(st);
	return result;
}

void task_13_1_1_vivod() {
	char text[100];
	printf("Введите строку со скобками (до 99 символов): ");
	scanf_s(" %99[^\n]", text, (unsigned)_countof(text));


	if (CheckBrackets(text)) {
		printf("Скобки расставлены правильно\n");
	}
	else {
		printf("Скобки расставлены НЕправильно\n");
	}
}


/* 
 N человек, обозначенных буквами A, B, C, ..., стоят по кругу.
 Каждый K-й выбывает, пока не останется один.
 Первые K-1 человек переходят из начала очереди в её конец
 (Dequeue + Enqueue), K-й выбывает (только Dequeue).*/


char Josephus(int n, int k) {
	struct Queue* q = CreateQueue();

	for (int i = 0; i < n; i++) {
		Enqueue(q, 'A' + i);
	}

	int left = n; 
	printf("Выбывают: ");
	while (left > 1) {

		for (int i = 1; i < k; i++) {
			char person = Dequeue(q);
			Enqueue(q, person);
		}

		printf("%c ", Dequeue(q));
		left--;
	}
	printf("\n");

	char winner = Dequeue(q);
	DestroyQueue(q);
	return winner;
}

void task_13_1_2() {
	int n, k;
	printf("Количество человек N (от 1 до 26): ");
	scanf_s("%d", &n);
	printf("Выбывает каждый K-й, K (от 1): ");
	scanf_s("%d", &k);

	if (n < 1 || n > 26 || k < 1) {
		printf("Неправильные N или K\n");
		return;
	}

	char winner = Josephus(n, k);
	printf("Остался: %c\n", winner);
}




void task_13_1_3() {
	char keys[100];
	printf("Введите нажатия клавиш ('<' - Backspace), до 99 символов: ");
	scanf_s(" %99[^\n]", keys, (unsigned)_countof(keys)); 


	struct Queue* keyboard = CreateQueue(); 
	struct Stack* text = CreateStack();     


	for (int i = 0; keys[i] != '\0'; i++) {
		Enqueue(keyboard, keys[i]);
	}


	int length = 0;
	while (!EmptyQueue(keyboard)) {
		char key = Dequeue(keyboard);

		if (key == '<') {

			if (!IsEmpty(text)) {
				Pop(text);
				length--;
			}
		}
		else {
			Push(text, key);
			length++;
		}
	}


	char result[100];
	result[length] = '\0';
	for (int i = length - 1; i >= 0; i--) {
		result[i] = Pop(text);
	}

	printf("Текст на экране: %s\n", result);

	DestroyQueue(keyboard);
	DestroyStack(text);
}


void main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	int item;
	do {
		printf("\n------------------------------\n");
		printf("Выберите нужную вам операцию:\n");
		printf("1: Задача 13.1.1 - проверка скобок (стек)\n");
		printf("2: Задача 13.1.2 - считалочка (очередь)\n");
		printf("3: Задача 13.1.3* - текст и Backspace (стек + очередь)\n");
		printf("0: Выйти из программы\n");

		if (scanf_s("%d", &item) != 1) {
			break;
		}

		switch (item) {
		case 1:
			task_13_1_1_vivod();
			break;

		case 2:
			task_13_1_2();
			break;
		case 3:
			task_13_1_3();
			break;
		}

	} while (item != 0);
}