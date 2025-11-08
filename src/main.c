#include "include/minishell.h"


/*
** Buduje dynamiczny prompt: lewa strona to wynik getcwd(), a prawa statyczny
** sufiks z nazwa powloki. W razie bledu pobierania katalogu przechodzimy na
** prosty "$> " aby nadal umozliwic interakcje.
*/
char    *generate_prompt(void)
{
    char    *prompt;
    char    path[PATH_MAX];
    const char *name = " $piwkomuszla$> ";

    if (getcwd(path, sizeof(path)) == NULL)
    {
        perror("getcwd");
        return ft_strdup("$> ");
    }
    prompt = ft_strjoin(path, name);
    return prompt;
}

/*
** Owijka na readline(): kazde odczytanie linii ma swiezo wygenerowany prompt,
** dzieki czemu zmiana katalogu widoczna jest od razu.
*/
char    *_ft_readline(void)
{
    char    *buffer;
    char    *prompt = generate_prompt();

    buffer = readline(prompt);
    free(prompt);
    return buffer;
}

/*
** Prosty dispatcher dla pojedynczego polecenia bez potokow i redirekcji.
** Na tym etapie powloka potrafi wywolac jedynie wybrane wbudowane; kazde
** inne polecenie konczy sie jasnym komunikatem diagnostycznym.
*/
static int handle_simple_command(t_list *tokens)
{
    /* Zamienia liste tokenow z parsera na klasyczne argv zakonczone NULL-em */
    char **argv = tokens_to_argv_words(tokens);
    int status = 0;

    /* Pusta linia albo blad alokacji: nic nie uruchamiamy */
    if (!argv || !argv[0])
    {
        free_argv(argv);
        return 0;
    }

    /* Minimalna obsluga polecen wbudowanych (bez potokow i redirekcji) */
    if (ft_strncmp(argv[0], "pwd", 3) == 0 && ft_strlen(argv[0]) == 3)
        cmd_pwd();
    else if (ft_strncmp(argv[0], "echo", 4) == 0 && ft_strlen(argv[0]) == 4)
        status = cmd_echo(argv);
    else if (ft_strncmp(argv[0], "exit", 4) == 0 && ft_strlen(argv[0]) == 4)
        cmd_exit();
    else
        fprintf(stderr, "minishell: external commands not implemented yet\n");

    free_argv(argv);
    return status;
}

int main(void)
{
    char    *line;

    /*
    ** Przygotuj powloke: konfiguruj reakcje na sygnaly w procesie macierzystym
    ** i wypisz banner, aby uzytkownik mial informacje zwrotna po starcie.
    */
    install_parent_signals();
    print_intro();
    while (1)
    {
        /* Czekaj na wejscie od uzytkownika */
        line = _ft_readline();
        if (!line) /* Ctrl-D */
        {
            printf("exit\n");
            break;
        }
        if (*line)
        {
            /* Zachowaj niepuste komendy w historii readline */
            add_history(line);
        }


        t_list *tokens = tokenize(line);
        /*
        ** Tokenizacja sie nie powiodla: brak tokenow oznacza ze powloka moze
        ** po prostu zaakceptowac kolejna komende zamiast brutalnie wychodzic.
        */
        if (!tokens) { free(line); continue; }

        /*
        ** Pomoc diagnostyczna: wypisz tokeny dopoki parser nie bedzie gotowy.
        ** Pozwala to szybo zweryfikowac dzialanie lexer'a zanim dodamy AST.
        */
        t_list *cur = tokens;
        while (cur)
        {
            t_token *t = (t_token*)cur->content;
            if (t)
                printf("tokens: %s\n", t->value);
            cur = cur->next;
        }
        /*
        ** Na razie uruchamiamy tylko polecenia wbudowane bez operatorow; to
        ** miejsce bedzie pozniej zastapione przez pelny executor.
        */
        handle_simple_command(tokens);
        /* Posprzataj pamiec zaalokowana w tej iteracji */
        ft_lstclear(&tokens, token_free);
        free(line);
    }
    return (EXIT_SUCCESS);
}
