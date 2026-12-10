#pragma once

void levelorder(position root) {
    position red[100];
    int head = 0;
    int tail = 0;

    if (root == NULL)
        return;

    red[tail++] = root;

    while (head < tail) {
        position current = red[head++];

        printf("%d ", current->br);

        if (current->left != NULL)
            red[tail++] = current->left;

        if (current->right != NULL)
            red[tail++] = current->right;
    }
}