#ifndef __TELEMETRY_H__
#define __TELEMETRY_H__

typedef struct {
  char timestamp[20];
  double temperature;
  double humidity;
} TelemetryRecord;

typedef struct {
  unsigned int count;
  double min;
  double max;
  double average;
} TelemetryStats;

typedef struct {
  TelemetryStats temperature;
  TelemetryStats humidity;
} TelemetryReport;

/* Analyze a CSV file and generate statistics */
int telemetry_analyze_csv(const char *filename, TelemetryReport *report);

#endif // __TELEMETRY_H__
