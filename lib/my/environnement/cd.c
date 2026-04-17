/*
** EPITECH PROJECT, 2025
** mini shell 1
** File description:
** mini shell 1.c
*/

#include "../../../my.h"

int my_strncmp(char *s1, char *s2, unsigned int n)
{
    unsigned int i = 0;

    while (i < n && s1[i] && s2[i]) {
        if (s1[i] != s2[i])
            return ((unsigned char)s1[i] - (unsigned char)s2[i]);
        i++;
    }
    if (i == n)
        return 0;
    return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

char *get_env_value(char **env, char *name)
{
    int len = my_strlen(name);

    for (int i = 0; env[i]; i++) {
        if (my_strncmp(env[i], name, len) == 0 && env[i][len] == '=') {
            return env[i] + len + 1;
        }
    }
    return NULL;
}

static char *vague(shell_t *shell, char *path)
{
    char *home = get_env_value(shell->env, "HOME");
    char *result;
    int i = 0;

    if (!home || path[0] != '~')
        return path;
    result = malloc(my_strlen(home) + my_strlen(path));
    if (!result)
        return NULL;
    while (home[i]) {
        result[i] = home[i];
        i++;
    }
    for (int j = 1; path[j]; j++) {
        result[i] = path[j];
        i++;
    }
    result[i] = '\0';
    return result;
}

static void set_pwd_env(shell_t *shell, char *name, char *value)
{
    int index = search_env(shell->env, name);

    if (index != -1)
        update_env(shell, index, name, value);
    else
        add_env(shell, name, value);
}

static void update_pwd(shell_t *shell, char *old_pwd)
{
    char cwd[1000];

    if (getcwd(cwd, sizeof(cwd)) == NULL)
        return;
    set_pwd_env(shell, "PWD", cwd);
    if (old_pwd)
        set_pwd_env(shell, "OLDPWD", old_pwd);
}

static char *get_dir(shell_t *shell)
{
    char *str;

    if (!shell->arg[1] || my_strcmp(shell->arg[1], "~") == 0) {
        str = get_env_value(shell->env, "HOME");
        if (!str)
            my_putstr("cd: HOME not set.\n");
        return str;
    }
    if (my_strcmp(shell->arg[1], "-") == 0) {
        str = get_env_value(shell->env, "OLDPWD");
        if (!str) {
            my_putstr("cd: OLDPWD not set.\n");
            return NULL;
        }
        my_putstr(str);
        my_putchar('\n');
        return str;
    }
    return vague(shell, shell->arg[1]);
}

static void suite(shell_t *shell, char *old_pwd, int should_free, char *target)
{
    update_pwd(shell, old_pwd);
    if (should_free)
        free(target);
}

void command_cd(shell_t *shell)
{
    char *target;
    char cwd[1000];
    char *old_pwd = NULL;
    int should_free = 0;

    if (getcwd(cwd, sizeof(cwd)))
        old_pwd = cwd;
    target = get_dir(shell);
    if (!target)
        return;
    should_free = (shell->arg[1] && shell->arg[1][0] == '~'
        && target != shell->arg[1]);
    if (chdir(target) == -1) {
        perror("cd");
        if (should_free)
            free(target);
        return;
    }
    suite(shell, old_pwd, should_free, target);
}
