#include "telemetry.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Initialize statistics.
 */
static void init_stats(TelemetryStats *stats) {
  stats->count = 0;
  stats->min = 0.0;
  stats->max = 0.0;
  stats->average = 0.0;
}

/*
 * Update statistics with a new measurement.
 */
static void update_stats(TelemetryStats *stats, double value, double *sum) {
  if (stats->count == 0) {
    stats->min = value;
    stats->max = value;
  } else {
    if (value < stats->min)
      stats->min = value;

    if (value > stats->max)
      stats->max = value;
  }

  stats->count++;
  *sum += value;
}

/*
 * Analyze a CSV file and generate statistics.
 */
int telemetry_analyze_csv(const char *filename, TelemetryReport *report) {
  FILE *file;
  char line[256];

  double temperature_sum = 0.0;
  double humidity_sum = 0.0;

  if (filename == NULL || report == NULL)
    return -1;

  file = fopen(filename, "r");

  if (file == NULL) {
    perror("Error opening CSV file");
    return -1;
  }

  init_stats(&report->temperature);
  init_stats(&report->humidity);

  /* Skip CSV header */
  if (fgets(line, sizeof(line), file) == NULL) {
    fclose(file);
    return -1;
  }

  while (fgets(line, sizeof(line), file) != NULL) {

    char *timestamp;
    char *temperature;
    char *humidity;

    timestamp = strtok(line, ",");
    temperature = strtok(NULL, ",");
    humidity = strtok(NULL, ",\r\n");

    if (timestamp == NULL || temperature == NULL || humidity == NULL) {
      continue;
    }

    double temp = strtod(temperature, NULL);
    double hum = strtod(humidity, NULL);

    update_stats(&report->temperature, temp, &temperature_sum);

    update_stats(&report->humidity, hum, &humidity_sum);
  }

  fclose(file);

  if (report->temperature.count == 0)
    return -1;

  report->temperature.average = temperature_sum / report->temperature.count;

  report->humidity.average = humidity_sum / report->humidity.count;

  return 0;
}
