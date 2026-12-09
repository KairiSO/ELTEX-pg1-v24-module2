#include <stdio.h>
#include <stddef.h>

#include "contact_service.h"
#include "contact_repository.h"
#include "contact_tree.h"

/*
После стольких изменений дерево перестраивается,
чтобы не вырождаться в список.
*/
#define BALANCE_INTERVAL 16

static ContactNode *root = NULL;
static int changes_since_balance = 0;

static void balance_after_change(void)
{
    ++changes_since_balance;

    if (changes_since_balance >= BALANCE_INTERVAL)
    {
        tree_rebalance(&root);
        changes_since_balance = 0;
    }
}

static int contact_is_valid(const Contact *contact)
{
    if (!contact)
    {
        return 0;
    }

    if (!contact->last_name || !contact->last_name[0])
    {
        return 0;
    }

    if (!contact->first_name || !contact->first_name[0])
    {
        return 0;
    }

    return 1;
}

int service_init(const char *conninfo)
{
    if (repo_init(conninfo) != 0)
    {
        return -1;
    }

    if (repo_load_tree(&root) != 0)
    {
        tree_clear(root);
        root = NULL;

        repo_close();

        return -1;
    }

    tree_rebalance(&root);

    return 0;
}

void service_shutdown(void)
{
    tree_clear(root);
    root = NULL;

    repo_close();
}

int service_add(Contact *contact)
{
    if (!contact_is_valid(contact))
    {
        contact_free(contact);
        return -1;
    }

    int new_id = repo_insert(contact);

    if (new_id < 0)
    {
        contact_free(contact);
        return -1;
    }

    contact->id = new_id;

    tree_insert(&root, contact);

    balance_after_change();

    return 0;
}

int service_update(Contact *contact)
{
    if (!contact_is_valid(contact) || contact->id <= 0)
    {
        contact_free(contact);
        return -1;
    }

    if (repo_update(contact) != 0)
    {
        contact_free(contact);
        return -1;
    }

    tree_remove(&root, contact->id, 1);
    tree_insert(&root, contact);

    balance_after_change();

    return 0;
}

int service_delete(int id)
{
    if (id <= 0)
    {
        return -1;
    }

    if (repo_delete(id) != 0)
    {
        return -1;
    }

    tree_remove(&root, id, 1);

    balance_after_change();

    return 0;
}

void service_print(void)
{
    if (!root)
    {
        puts("Список контактов пуст.");
        return;
    }

    tree_print(root);
}

int service_count(void)
{
    return tree_count(root);
}

void service_print_page(int page, int page_size)
{
    int total = tree_count(root);

    if (total == 0)
    {
        puts("Список контактов пуст.");
        return;
    }

    int total_pages = (total + page_size - 1) / page_size;
    int start = page * page_size;
    int end = start + page_size;

    if (end > total)
    {
        end = total;
    }

    printf("Страница %d из %d (всего контактов: %d)\n\n",
           page + 1, total_pages, total);

    for (int i = start; i < end; ++i)
    {
        ContactNode *node = tree_get_at(root, i);
        if (!node)
        {
            continue;
        }

        const Contact *c = node->contact;

        printf("[%d] %s %s",
               c->id,
               c->last_name ? c->last_name : "",
               c->first_name ? c->first_name : "");

        if (c->middle_name && c->middle_name[0])
        {
            printf(" %s", c->middle_name);
        }

        putchar('\n');

        print_optional_field("Место работы", c->company);
        print_optional_field("Должность", c->position);
        print_optional_field("Телефон", c->phone);
        print_optional_field("E-mail", c->email);
        print_optional_field("Соцсети", c->social);
        print_optional_field("Мессенджеры", c->messenger);

        putchar('\n');
    }
}