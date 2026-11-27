#include <stdio.h>
#include <stdlib.h>

#include "telemetry.h"

/*
 * Display statistics for one measurement type.
 */
static void print_stats(const char *name, TelemetryStats stats)
{
    printf("%s:\n", name);

    printf("    Number of measurements: %u\n", stats.count);
    printf("    Minimum: %.2f\n", stats.min);
    printf("    Maximum: %.2f\n", stats.max);
    printf("    Average: %.2f\n", stats.average);
}

int main(int argc, char *argv[])
{
    TelemetryReport report;

    /* Check command-line arguments */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Analyze CSV using libtelemetry */
    if (telemetry_analyze_csv(argv[1], &report) != 0) {
        fprintf(stderr, "Failed to analyze CSV file.\n");
        return EXIT_FAILURE;
    }

    /* Display report */
    printf("\n========== TELEMETRY REPORT ==========\n\n");

    print_stats("Temperature", report.temperature);

    printf("\n");

    print_stats("Humidity", report.humidity);

    printf("\n======================================\n");

    return EXIT_SUCCESS;
}
