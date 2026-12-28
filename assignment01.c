#include <stdio.h>

void showParticipants(int status[], int total, int leader)
{
    printf("\nparticipants\n");
    printf("node\tstate\n");

    for (int i = 1; i <= total; i++)
    {
        printf("%d\t%s\n", i, status[i] ? "ACTIVE" : "FAILED");
    }

    if (leader != -1 && status[leader])
        printf("\ncurrent leader : node %d\n", leader);
    else
        printf("\ncurrent leader : none\n");
}

int main()
{
    int n, choice;
    int status[100];
    int starter;
    int leader = -1;

    printf("enter no. of nodes: ");
    scanf("%d", &n);

    printf("\nenter node status (1 is active, 0 is failed)\n");

    for (int i = 1; i <= n; i++)
    {
        printf("node %d : ", i);
        scanf("%d", &status[i]);
    }

    do
    {
        printf("\nchoose:\n");
        printf("1. conduct an election\n");
        printf("2. update node's status\n");
        printf("3. view all nodes\n");
        printf("4. exit\n");
        printf("choose: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
        {
            printf("enter initiating node: ");
            scanf("%d", &starter);

            if (starter < 1 || starter > n)
            {
                printf("invalid node, please try again\n");
                break;
            }

            if (status[starter] == 0)
            {
                printf("node %d is FAILED and can't start an election.\n", starter);
                break;
            }

            printf("\nelection started by node %d\n\n", starter);

            leader = starter;
            int current = starter;

            while (1)
            {
                int higherFound = 0;
                int replies[100];
                int replyCount = 0;

                for (int i = current + 1; i <= n; i++)
                {
                    printf("node %d --> node %d : election\n", current, i);

                    if (status[i])
                    {
                        replies[replyCount++] = i;
                        higherFound = 1;
                    }
                    else
                    {
                        printf("node %d is DOWN.\n", i);
                    }
                }

                printf("\n");

                if (!higherFound)
                    break;

                leader = replies[replyCount - 1];

                for (int i = 0; i < replyCount; i++)
                {
                    printf("node %d --> node %d : OK\n", replies[i], current);
                }

                printf("\n");

                current = leader;
            }

            printf("node %d becomes the new coordinator.\n\n", leader);

            printf("coordinator announcement:\n");
            for (int i = 1; i <= n; i++)
            {
                if (i != leader && status[i])
                {
                    printf("node %d --> node %d : I am coordinator\n",
                           leader, i);
                }
            }
            break;
        }

        case 2:
        {
            int node, newState;

            printf("enter no. number: ");
            scanf("%d", &node);

            if (node < 1 || node > n)
            {
                printf("invalid node\n");
                break;
            }

            printf("enter status (1 is active / 0 is failed): ");
            scanf("%d", &newState);

            status[node] = newState;

            printf("status updated successfully.\n");
            break;
        }

        case 3:
            showParticipants(status, n, leader);
            break;

        case 4:
            printf("program is terminated.\n");
            break;

        default:
            printf("invalid choice.\n");
        }

    } while (choice != 4);

    return 0;
}