#ifndef CONTACT_TREE_H
#define CONTACT_TREE_H

#include "contact.h"

typedef struct ContactNode
{
    Contact *contact;

    struct ContactNode *left;
    struct ContactNode *right;
} ContactNode;

/*
Вставляет контакт в бинарное дерево поиска.
Порядок определяется функцией contact_compare.
*/
ContactNode *tree_insert(ContactNode **root, Contact *contact);

/*
Ищет узел по id контакта.
*/
ContactNode *tree_find(const ContactNode *root, int id);

/* Возвращает количество узлов в дереве. */
int tree_count(const ContactNode *root);

/*
Возвращает узел с индексом index (0-based) в порядке возрастания
или NULL, если index вне диапазона.
*/
ContactNode *tree_get_at(const ContactNode *root, int index);

void tree_remove(ContactNode **root, int id, int free_contact);

void tree_clear(ContactNode *root);

void tree_print(const ContactNode *root);

/* Возвращает высоту дерева (0 для пустого дерева). */
int tree_height(const ContactNode *root);

/* Перестраивает дерево так, чтобы оно стало сбалансированным по высоте. */
void tree_rebalance(ContactNode **root);

void print_optional_field(const char *label, const char *value);

#endif
