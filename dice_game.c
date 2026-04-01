#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

enum GuessType
{
    GUESS_BIG = 1,
    GUESS_SMALL = 2,
    GUESS_TRIPLE = 3
};

static void print_welcome(void)
{
    printf("\n");
    printf("                ****---------掷骰子游戏----------****\n\n");
    printf("                电脑每次随机模拟掷骰子（骰子数3颗,每个骰子1-6点）!\n");
    printf("                由您下注积分值，然后猜测骰子的和是 大、小 还是豹子!\n");
    printf("                豹子就是几个骰子的值都一样！例如 3 3 3 !\n\n");
    printf("                如果猜对了大、小，电脑就赔您下注的分数!\n");
    printf("                当然，如果猜错了，您也得赔电脑下注的分数!\n\n");
    printf("                如果您猜对了是豹子!\n");
    printf("                电脑就赔您下注分数的5倍；猜错则您赔5倍!\n\n");
    printf("                请记住：您和电脑的最初积分都是2000！\n");
    printf("                怎么样，跃跃欲试了吗？祝您好运！\n\n");
    printf("                ****---------------------------****\n\n");
}

static int read_int(const char *prompt, int *value)
{
    int rc;
    printf("%s", prompt);
    rc = scanf("%d", value);
    if (rc != 1)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
        return 0;
    }
    return 1;
}

int main(void)
{
    int user_score = 2000;
    int cpu_score = 2000;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    srand((unsigned int)time(NULL));
    print_welcome();

    while (1)
    {
        int choice;
        int bet;
        int d1, d2, d3;
        int sum;
        int is_triple;
        int win = 0;
        int delta;
        const char *guess_text;

        if (!read_int("请选择：0 退出 1 买大 2 买小 3 买豹子：", &choice))
        {
            printf("输入无效，只能输入1-3，请重新输入！\n");
            continue;
        }

        if (choice == 0)
        {
            break;
        }

        if (choice < 1 || choice > 3)
        {
            printf("输入无效，只能输入1-3，请重新输入！\n");
            continue;
        }

        if (!read_int("请输入下注的分值:", &bet))
        {
            printf("输入无效，请输入整数分值！\n");
            continue;
        }

        if (bet < 0)
        {
            printf("下注不能为负数，请重新选择！\n");
            continue;
        }

        if (bet > user_score)
        {
            printf("您没那么多积分，输入无效，请重新输入！\n");
            continue;
        }

        d1 = rand() % 6 + 1;
        d2 = rand() % 6 + 1;
        d3 = rand() % 6 + 1;

        sum = d1 + d2 + d3;
        is_triple = (d1 == d2 && d2 == d3);

        if (choice == GUESS_BIG)
        {
            guess_text = "大";
            win = (sum > 10);
            delta = bet;
        }
        else if (choice == GUESS_SMALL)
        {
            guess_text = "小";
            win = (sum <= 10);
            delta = bet;
        }
        else
        {
            guess_text = "豹子";
            win = is_triple;
            delta = bet * 5;
        }

        printf("电脑掷骰子的结果是:%d %d %d ,您猜的是 %s! ", d1, d2, d3, guess_text);

        if (win)
        {
            user_score += delta;
            cpu_score -= delta;
            printf("恭喜，您猜对了！赢得了%d积分!\n", delta);
        }
        else
        {
            user_score -= delta;
            cpu_score += delta;
            printf("很遗憾，您猜错了！输掉了%d积分!\n", delta);
        }

        printf("\n目前您的积分是：%d，电脑的积分是：%d\n\n", user_score, cpu_score);

        if (user_score <= 0)
        {
            printf("糟糕，你积分用完啦！下次再玩儿吧！\n\n");
        }
        if (cpu_score <= 0)
        {
            printf("恭喜你把电脑赢破产了！\n\n");
        }
    }

    printf("感谢您使用我们的程序！欢迎下次再玩儿！\n");
    return 0;
}
