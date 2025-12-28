#ifndef INPUT_H
#define INPUT_H

int getValidInt(const char *prompt, int *out);
int getValidFloat(const char *prompt, float *out);
int getValidCategory(const char *prompt, char *out, int maxLen);
int getValidDate(int *day, int *month, int *year);

#endif
