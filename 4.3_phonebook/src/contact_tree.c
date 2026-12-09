#include <stdio.h>
#include <stdlib.h>

#include "contact_tree.h"

static ContactNode *node_new(Contact *contact)
{
    ContactNode *node = malloc(sizeof(*node));

    if (!node)
    {
        return NULL;
    }

    node->contact = contact;
    node->left = NULL;
    node->right = NULL;

    return node;
}

static ContactNode *insert_node(ContactNode *node, Contact *contact)
{
    if (!node)
    {
        return node_new(contact);
    }

    if (contact_compare(contact, node->contact) < 0)
    {
        node->left = insert_node(node->left, contact);
    }
    else
    {
        node->right = insert_node(node->right, contact);
    }

    return node;
}

ContactNode *tree_insert(ContactNode **root, Contact *contact)
{
    if (!root || !contact)
    {
        return NULL;
    }

    if (!*root)
    {
        *root = node_new(contact);
        return *root;
    }

    return insert_node(*root, contact);
}

ContactNode *tree_find(const ContactNode *root, int id)
{
    if (!root)
    {
        return NULL;
    }

    if (root->contact && root->contact->id == id)
    {
        return (ContactNode *)root;
    }

    ContactNode *found = tree_find(root->left, id);

    if (found)
    {
        return found;
    }

    return tree_find(root->right, id);
}

int tree_count(const ContactNode *root)
{
    if (!root)
    {
        return 0;
    }

    return 1 + tree_count(root->left) + tree_count(root->right);
}

static ContactNode *get_at(const ContactNode *node, int *index, int target)
{
    if (!node)
    {
        return NULL;
    }

    ContactNode *found = get_at(node->left, index, target);

    if (found)
    {
        return found;
    }

    if (*index == target)
    {
        return (ContactNode *)node;
    }

    ++(*index);

    return get_at(node->right, index, target);
}

ContactNode *tree_get_at(const ContactNode *root, int index)
{
    if (index < 0)
    {
        return NULL;
    }

    int current = 0;

    return get_at(root, &current, index);
}

static ContactNode *detach_node(ContactNode *node,
                                Contact *target,
                                int free_contact,
                                int *removed)
{
    if (!node)
    {
        return NULL;
    }

    if (node->contact == target)
    {
        if (!node->left)
        {
            ContactNode *right = node->right;

            if (free_contact)
            {
                contact_free(node->contact);
            }

            free(node);

            *removed = 1;

            return right;
        }

        if (!node->right)
        {
            ContactNode *left = node->left;

            if (free_contact)
            {
                contact_free(node->contact);
            }

            free(node);

            *removed = 1;

            return left;
        }

        ContactNode *successor = node->right;

        while (successor->left)
        {
            successor = successor->left;
        }

        node->contact = successor->contact;
        successor->contact = target;

        int child_removed = 0;

        node->right = detach_node(node->right, target, free_contact, &child_removed);

        *removed = 1;

        return node;
    }

    node->left = detach_node(node->left, target, free_contact, removed);

    if (*removed)
    {
        return node;
    }

    node->right = detach_node(node->right, target, free_contact, removed);

    return node;
}

void tree_remove(ContactNode **root, int id, int free_contact)
{
    if (!root || !*root)
    {
        return;
    }

    ContactNode *node = tree_find(*root, id);

    if (!node)
    {
        return;
    }

    int removed = 0;

    *root = detach_node(*root, node->contact, free_contact, &removed);
}

void tree_clear(ContactNode *root)
{
    if (!root)
    {
        return;
    }

    tree_clear(root->left);
    tree_clear(root->right);

    contact_free(root->contact);
    free(root);
}

void print_optional_field(const char *label, const char *value)
{
    if (value && value[0])
    {
        printf("  %s: %s\n", label, value);
    }
}

static void print_node(const ContactNode *node)
{
    const Contact *contact = node->contact;

    printf("ID %d: %s %s",
           contact->id,
           contact->last_name ? contact->last_name : "",
           contact->first_name ? contact->first_name : "");

    if (contact->middle_name && contact->middle_name[0])
    {
        printf(" %s", contact->middle_name);
    }

    putchar('\n');

    print_optional_field("Место работы", contact->company);
    print_optional_field("Должность", contact->position);
    print_optional_field("Телефон", contact->phone);
    print_optional_field("E-mail", contact->email);
    print_optional_field("Соцсети", contact->social);
    print_optional_field("Мессенджеры", contact->messenger);

    putchar('\n');
}

void tree_print(const ContactNode *root)
{
    if (!root)
    {
        return;
    }

    tree_print(root->left);
    print_node(root);
    tree_print(root->right);
}

int tree_height(const ContactNode *root)
{
    if (!root)
    {
        return 0;
    }

    int left = tree_height(root->left);
    int right = tree_height(root->right);

    return 1 + (left > right ? left : right);
}

static void collect_nodes(ContactNode *node, ContactNode **nodes, int *index)
{
    if (!node)
    {
        return;
    }

    collect_nodes(node->left, nodes, index);

    nodes[*index] = node;
    ++(*index);

    collect_nodes(node->right, nodes, index);
}

static ContactNode *build_balanced(ContactNode **nodes, int left, int right)
{
    if (left > right)
    {
        return NULL;
    }

    int middle = left + (right - left) / 2;
    ContactNode *node = nodes[middle];

    node->left = build_balanced(nodes, left, middle - 1);
    node->right = build_balanced(nodes, middle + 1, right);

    return node;
}

void tree_rebalance(ContactNode **root)
{
    if (!root || !*root)
    {
        return;
    }

    int count = tree_count(*root);

    ContactNode **nodes = malloc((size_t)count * sizeof(*nodes));

    if (!nodes)
    {
        return;
    }

    int index = 0;

    collect_nodes(*root, nodes, &index);

    *root = build_balanced(nodes, 0, count - 1);

    free(nodes);
}
