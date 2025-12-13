#include "include/minishell.h"

int main(void)
{
    char    *line;
    t_list  *tokens;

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


        tokens = tokenize(line);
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
        exec_simple_command(tokens);
        /* Posprzataj pamiec zaalokowana w tej iteracji */
        ft_lstclear(&tokens, token_free);
        free(line);
    }
    return (EXIT_SUCCESS);
}
