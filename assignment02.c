#include <stdio.h>

#define MAX_PROC 10
#define MAX_MSG 20
#define MAX_TICK 100

struct message
{
    int sender;
    int receiver;
    int leave_time;
    int send_tick;
    int timestamp;
    int arrive_old;
    int arrive_new;
};

int n, m;
int rate[MAX_PROC];
struct message msg[MAX_MSG];

int original[MAX_TICK][MAX_PROC];
int corrected[MAX_TICK][MAX_PROC];
int changed[MAX_TICK][MAX_PROC];

void read_input(void);
int simulate(void);
void print_table(char *title, int table[MAX_TICK][MAX_PROC], int ticks, int mark);
void print_messages(void);

int main(void)
{
    int ticks;

    printf("LAMPORT LOGICAL CLOCK ALGORITHM\n");

    read_input();
    ticks = simulate();

    print_table("CLOCK VALUES WITHOUT CORRECTION", original, ticks, 0);
    print_table("CLOCK VALUES AFTER LAMPORT CORRECTION", corrected, ticks, 1);
    print_messages();

    return 0;
}

void read_input(void)
{
    int i, s, r, t;

    do
    {
        printf("enter no. of processes (2-%d): ", MAX_PROC);
        scanf("%d", &n);
    } while (n < 2 || n > MAX_PROC);

    for (i = 0; i < n; i++)
    {
        do
        {
            printf("enter clock rate of P%d (value added per tick, > 0): ", i + 1);
            scanf("%d", &rate[i]);
        } while (rate[i] <= 0);
    }

    do
    {
        printf("\nenter no. of messages (1-%d): ", MAX_MSG);
        scanf("%d", &m);
    } while (m < 1 || m > MAX_MSG);

    for (i = 0; i < m; i++)
    {
        printf("\nmessage %d\n", i + 1);
        while (1)
        {
            printf("  sender process (1-%d)   : ", n);
            scanf("%d", &s);
            printf("  reciever process (1-%d) : ", n);
            scanf("%d", &r);
            printf("  time at which it leaves P%d: ", s);
            scanf("%d", &t);

            if (s < 1 || s > n || r < 1 || r > n)
                printf("  invalid process no. enter again.\n");
            else if (s == r)
                printf("  sender and receiver must be different. enter again.\n");
            else if (t <= 0 || t % rate[s - 1] != 0)
                printf("  P%d's clock only shows multiples of %d. enter again.\n",
                       s, rate[s - 1]);
            else if (t / rate[s - 1] + 1 >= MAX_TICK)
                printf("  time too large for this simulation. enter again.\n");
            else
                break;
        }
        msg[i].sender = s - 1;
        msg[i].receiver = r - 1;
        msg[i].leave_time = t;
        msg[i].send_tick = t / rate[s - 1];
    }
}

int simulate(void)
{
    int i, j, t, last_tick = 0;

    for (j = 0; j < m; j++)
        if (msg[j].send_tick + 1 > last_tick)
            last_tick = msg[j].send_tick + 1;
    last_tick++;

    for (i = 0; i < n; i++)
    {
        original[0][i] = 0;
        corrected[0][i] = 0;
        changed[0][i] = 0;
    }

    for (t = 1; t <= last_tick; t++)
    {
        for (i = 0; i < n; i++)
        {
            original[t][i] = t * rate[i];
            corrected[t][i] = corrected[t - 1][i] + rate[i];
            changed[t][i] = 0;
        }

        for (j = 0; j < m; j++)
        {
            if (msg[j].send_tick + 1 == t)
            {
                int r = msg[j].receiver;
                msg[j].arrive_old = corrected[t][r];

                if (corrected[t][r] <= msg[j].timestamp)
                { /* Lamport's rule */
                    corrected[t][r] = msg[j].timestamp + 1;
                    changed[t][r] = 1;
                }
                msg[j].arrive_new = corrected[t][r];
            }
        }

        for (j = 0; j < m; j++)
            if (msg[j].send_tick == t)
                msg[j].timestamp = corrected[t][msg[j].sender];
    }

    return last_tick;
}

void print_table(char *title, int table[MAX_TICK][MAX_PROC], int ticks, int mark)
{
    int i, t;

    printf("\n\n%s\n", title);
    printf("%-6s", "tick");
    for (i = 0; i < n; i++)
        printf("     P%d  ", i + 1);
    printf("\n");

    for (t = 0; t <= ticks; t++)
    {
        printf("%-6d", t);
        for (i = 0; i < n; i++)
        {
            if (mark && changed[t][i])
                printf("%7d* ", table[t][i]);
            else
                printf("%7d  ", table[t][i]);
        }
        printf("\n");
    }
    if (mark)
        printf("(* = clock corrected on receiving a message)\n");
}

void print_messages(void)
{
    int j;

    printf("\n\nMESSAGE DETAILS\n");
    printf("%-5s %-9s %-10s %-11s %-12s %-10s\n",
           "msg", "from->to", "leaves at", "timestamp", "arrives at", "clock set");

    for (j = 0; j < m; j++)
    {
        printf("M%-4d P%d->P%-5d %-10d %-11d %-12d %-10d %s\n",
               j + 1, msg[j].sender + 1, msg[j].receiver + 1,
               msg[j].leave_time, msg[j].timestamp,
               msg[j].arrive_old, msg[j].arrive_new,
               (msg[j].arrive_old != msg[j].arrive_new) ? "CORRECTED" : "OK");
    }
}