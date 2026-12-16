// 履歴の管理: 線形リストによる実装
// TODO と書かれた関数を実装してください
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"

// 線形リストの要素: コマンド1つ分
typedef struct command Command;
struct command {
    char str[COMMAND_LEN];  // コマンドの文字列
    Command *next;          // 次 (1つ新しい) のコマンド
};

struct history {
    Command *begin;  // 最も古いコマンド (履歴が空なら NULL)
};

History *init_history(void) {
    History *his = malloc(sizeof(History));
    if (his == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    his->begin = NULL;
    return his;
}

void free_history(History *his) {
    Command *p = his->begin;
    while(p != NULL){
        Command *next = p->next;
        free(p);
        p=next;
    }
    free(his);
}

int push_history(History *his, const char *command) {
    Command*q =malloc(sizeof(Command));
    if (q==NULL){
        return 0;
    }
    strncpy(q->str, command, COMMAND_LEN - 1);
    q->str[COMMAND_LEN -1]='\0';
    q->next=NULL;

    if (his->begin == NULL){
        his->begin= q;
    return 1;
    }

    Command *p=his->begin;
    while (p->next !=NULL){
        p=p->next;
    }
    p->next = q;
    return 1;
}
    

void pop_history(History *his) {
    
    if (his->begin == NULL) {
        return;
    }
    if (his->begin->next == NULL) {
        free(his->begin);
        his->begin = NULL;
        return;
    }

    Command *p = his->begin;
    while (p->next->next != NULL) {
        p = p->next;
    }
    free(p->next);
    p->next = NULL;

}

size_t count_history(const History *his) {
    size_t n = 0;
    for (const Command *p = his->begin; p != NULL; p = p->next) {
        n++;
    }
    return n;
}

const char *get_history(const History *his, size_t i) {
     const Command *p = his->begin;
    while (p != NULL && i > 0) {  // 先頭から i 回進む
        p = p->next;
        i--;
    }
    if (p == NULL) {
        return NULL;
    }
    return p->str;
}

