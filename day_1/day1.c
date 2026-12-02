#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
  int value;
  char *key;
  struct Node *next;
} Node;

typedef struct Count {
  int value;
  char *key;
} Count;

// copied off the internet
unsigned int hash(const char *key, unsigned int capacity) {
  unsigned int h = 5381;

  while (*key) {
    h = h * 33 + (unsigned char)*key++;
  }

  return h % capacity;
}

void do_count(Node *input, Count *c1, Count *c2, Count *c3) {
  if (input->value > c1->value) {
    c1->value = input->value;
    c1->key = input->key;
  } else if (input->value > c2->value) {
    c2->value = input->value;
    c2->key = input->key;
  } else if (input->value > c3->value) {
    c3->value = input->value;
    c3->key = input->key;
  }
}

Node *traverse(Node *n, char *key) {
  Node *p = n;
  while (p != NULL && strcmp(key, p->key)) {
    p = p->next;
  }
  return p;
}

void process(Node **map, int length, char *key, Count *c1, Count *c2,
             Count *c3) {

  unsigned int hashed = hash(key, length);
  Node *head = malloc(sizeof(Node));

  if (map[hashed] == NULL) {
    head->next = NULL;
    head->value = 1;
    head->key = strdup(key);
    map[hashed] = head;
    do_count(head, c1, c2, c3);
  } else {
    Node *p = map[hashed];

    Node *result = traverse(p, key);
    if (result == NULL) {
      head->next = p;
      head->value = 1;
      head->key = strdup(key);
      map[hashed] = head;
      do_count(head, c1, c2, c3);
    } else {
      result->value = 1 + result->value;
      do_count(result, c1, c2, c3);
    }
    p = NULL;
  }
}

int main(int argc, char *argv[]) {
  int length = atoi(argv[1]);
  Node **map = calloc(length, sizeof(Node *));
  Count *c1 = malloc(sizeof(Count));
  c1->value = 0;
  c1->key = "";
  Count *c2 = malloc(sizeof(Count));
  c2->value = 0;
  c2->key = "";
  Count *c3 = malloc(sizeof(Count));
  c3->value = 0;
  c3->key = "";

  FILE *file = fopen("input.txt", "r");

  if (file == NULL) {
    perror("fopen");
    return 1;
  }

  char *line = NULL;
  size_t capacity = 0;

  while (getline(&line, &capacity, file) != -1) {
    line[strcspn(line, "\r\n")] = '\0';
    process(map, length, line, c1, c2, c3);

    line = NULL;
    capacity = 0;
  }

  free(line);
  fclose(file);

  int res = atoi(c1->key) * atoi(c2->key) * atoi(c3->key);

  free(c1);
  free(c2);
  free(c3);
  printf("result is: %d\n", res);
}
