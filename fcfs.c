#include <stdio.h>

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int startTime;
    int waitingTime;
    int turnaroundTime;
    int completionTime;
};

int main() {

    struct Process p[50], temp;
    int n, i, j, currentTime = 0;
    int prevEnd;

    float totalWaiting = 0;
    float totalTurnaround = 0;

    printf("========================================\n");
    printf("      FCFS CPU ZAMANLAMA SIMULASYONU\n");
    printf("========================================\n");

    printf("Surec sayisini giriniz: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 50) {
        printf("Gecersiz surec sayisi!\n");
        return 1;
    }

    for (i = 0; i < n; i++) {

        p[i].id = i + 1;

        printf("\nP%d gelis zamani: ", p[i].id);
        if (scanf("%d", &p[i].arrivalTime) != 1) {
            printf("Gecersiz giris!\n");
            return 1;
        }

        printf("P%d CPU calisma suresi: ", p[i].id);
        if (scanf("%d", &p[i].burstTime) != 1) {
            printf("Gecersiz giris!\n");
            return 1;
        }

        if (p[i].arrivalTime < 0 || p[i].burstTime <= 0) {
            printf("Gecersiz zaman degeri!\n");
            return 1;
        }
    }

    for (i = 0; i < n - 1; i++) {

        for (j = 0; j < n - i - 1; j++) {

            if (p[j].arrivalTime > p[j + 1].arrivalTime) {

                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    printf("\n\nFCFS SONUCLARI\n");

    printf("-----------------------------------------------------------------------\n");

    printf("%-10s %-10s %-10s %-10s %-10s %-10s %-10s\n",
           "Surec", "Gelis", "CPU", "Baslama",
           "Bitis", "Bekleme", "Donus");

    printf("-----------------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {

        if (currentTime < p[i].arrivalTime) {
            currentTime = p[i].arrivalTime;
        }

        p[i].startTime = currentTime;

        p[i].completionTime = p[i].startTime + p[i].burstTime;

        p[i].waitingTime = p[i].startTime - p[i].arrivalTime;

        p[i].turnaroundTime =
            p[i].completionTime - p[i].arrivalTime;

        currentTime = p[i].completionTime;

        totalWaiting += p[i].waitingTime;
        totalTurnaround += p[i].turnaroundTime;

        printf("%-10d %-10d %-10d %-10d %-10d %-10d %-10d\n",
               p[i].id,
               p[i].arrivalTime,
               p[i].burstTime,
               p[i].startTime,
               p[i].completionTime,
               p[i].waitingTime,
               p[i].turnaroundTime);
    }

    printf("-----------------------------------------------------------------------\n");

    printf("\nOrtalama Bekleme Suresi: %.2f\n",
           totalWaiting / n);

    printf("Ortalama Donus Suresi: %.2f\n",
           totalTurnaround / n);

    printf("\nGANTT SEMASI\n");

    prevEnd = 0;
    printf("0");

    for (i = 0; i < n; i++) {

        if (p[i].startTime > prevEnd) {
            printf(" -- BOS -- %d", p[i].startTime);
        }

        printf(" -- P%d -- %d",
               p[i].id,
               p[i].completionTime);

        prevEnd = p[i].completionTime;
    }

    printf("\n");

    printf("\n========================================\n");
    printf("       SIMULASYON TAMAMLANDI\n");
    printf("========================================\n");

    return 0;
}