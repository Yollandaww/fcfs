#include <stdio.h>
#include <string.h>

int main()
{
    int n, AT[100], b[100], i, j, tmp, WT[100], TAT[100], time[100];
    int TotWT = 0, TotTA = 0;
    float AvWT, AvTA;
    char name[20][20], tmpName[20];

    printf("\t Algoritma CPU Scheduling FCFS \n");
    puts("");
    printf("Jumlah Proses\t= ");
    scanf("%d", &n);
    puts("");

    // Masukkan data yang diproses
    for (i = 0; i < n; i++)
    {
        printf("Nama Proses\t= ");
        scanf("%s", name[i]);
        printf("Arrival time\t= ");
        scanf("%d", &AT[i]);
        printf("Burst time\t= ");
        scanf("%d", &b[i]);
        puts("");
    }

    // Urutkan Data berdasarkan Arrival Time (Bubble Sort)
    for (i = 0; i < n; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (AT[i] > AT[j])
            {
                // Tukar nama
                strcpy(tmpName, name[i]);
                strcpy(name[i], name[j]);
                strcpy(name[j], tmpName);
                // Tukar arrival time
                tmp = AT[i];
                AT[i] = AT[j];
                AT[j] = tmp;
                // Tukar burst
                tmp = b[i];
                b[i] = b[j];
                b[j] = tmp;
            }
        }
    }

    time[0] = AT[0];
    puts("\n\t Tabel Proses ");
    puts("==========================================");
    printf("| No | Proses | Arrival Time | Burst |\n");
    puts("------------------------------------------");

    for (i = 0; i < n; i++)
    {
        printf("| %2d | %s \t | \t%d\t | %d\t |\n", i + 1, name[i], AT[i], b[i]);
        // Menghitung time, waiting time, dan turnaround time
        if (time[i] < AT[i])
        {
            time[i + 1] = AT[i] + b[i]; // Jika CPU idle menunggu proses datang
        }
        else
        {
            time[i + 1] = time[i] + b[i];
        }

        WT[i] = time[i] - AT[i]; // Wait start time - arrival
        // Koreksi logika wait time untuk FCFS sederhana tanpa idle gap handling manual:
        // Rumus modul: WT[i] = time[i] - AT[i]; (asumsi time[i] adalah start execution)

        TAT[i] = time[i + 1] - AT[i];
        TotWT += WT[i];
        TotTA += TAT[i];
    }
    puts("==========================================");

    printf("\tTotal waiting time\t= %d \n", TotWT);
    printf("\tTurn around time\t= %d \n", TotTA);

    puts("\n\t Tabel Waktu Proses ");
    puts("================================================");
    printf("| No | Proses | Waiting Time | Turn Around |\n");
    puts("------------------------------------------------");
    for (i = 0; i < n; i++)
    {
        printf("| %2d | %s \t | \t%d\t | \t%d\t |\n", i + 1, name[i], WT[i], TAT[i]);
    }
    puts("================================================");

    // Gantt Chart
    puts("\n");
    puts("\t Gant-Chart \n");
    for (i = 0; i < n; i++)
    {
        printf(" %s\t", name[i]);
    }
    puts("");
    for (i = 0; i < n; i++)
    {
        printf("|=======");
    }
    printf("|\n");
    printf("%d\t", AT[0]); // Start awal
    for (i = 1; i <= n; i++)
    {
        printf("%d\t", time[i]);
    }
    puts("\n");

    AvWT = (float)TotWT / n;
    AvTA = (float)TotTA / n;
    printf("\tAverage Waiting Time: %f\n", AvWT);
    printf("\tAverage Turn Around Time: %f\n", AvTA);

    return 0;
}