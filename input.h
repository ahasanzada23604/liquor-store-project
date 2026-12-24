/* Functions used to read and validate user input. */
#ifndef INPUT_H
#define INPUT_H

void read_line(const char *prompt, char *out, int size);
int read_int(const char *prompt, int min, int max);
double read_double(const char *prompt, double min, double max);
void read_text(const char *prompt, char *out, int size);
void read_phone(const char *prompt, char *out, int size);

#endif
