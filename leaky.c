#include <stdio.h>

int main()
{
    int bucket_size, output_rate, n;
    int packet[50];
    int i = 0, clock = 0;
    int bucket_content = 0;
    int before_add, after_add;

    // Input section
    printf("Enter the bucket size: ");
    scanf("%d", &bucket_size);

    printf("Enter the output rate: ");
    scanf("%d", &output_rate);

    printf("Enter the number of packets: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter size of packet %d: ", i + 1);
        scanf("%d", &packet[i]);
    }

    // Output section
    printf("\n================ Leaky Bucket Simulation ================\n");
    printf("Bucket Size : %d\n", bucket_size);
    printf("Output Rate : %d\n", output_rate);

    printf("\n----------------------------------------------------------\n");
    printf("Clock | Packet | Before Add | After Add | Status   | After Leak\n");
    printf("----------------------------------------------------------\n");

    // Process packets
    for (i = 0; i < n; i++)
    {
        clock++;
        before_add = bucket_content;

        if (bucket_content + packet[i] <= bucket_size)
        {
            after_add = bucket_content + packet[i];
            printf("%5d | %6d | %10d | %9d | Accepted | ",
                   clock, packet[i], before_add, after_add);

            bucket_content = after_add;
        }
        else
        {
            after_add = bucket_content;
            printf("%5d | %6d | %10d | %9d | Rejected | ",
                   clock, packet[i], before_add, after_add);
        }

        // Leakage
        if (bucket_content <= output_rate)
            bucket_content = 0;
        else
            bucket_content -= output_rate;

        printf("%10d\n", bucket_content);
    }

    // Continue leaking after last packet
    while (bucket_content > 0)
    {
        clock++;
        before_add = bucket_content;
        after_add = bucket_content;

        printf("%5d | %6d | %10d | %9d | -------- | ",
               clock, 0, before_add, after_add);

        if (bucket_content <= output_rate)
            bucket_content = 0;
        else
            bucket_content -= output_rate;

        printf("%10d\n", bucket_content);
    }

    printf("----------------------------------------------------------\n");
    printf("Bucket is now empty.\n");

    return 0;
}