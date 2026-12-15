#ifndef EXTERNAL_EXECUTOR_H
#define EXTERNAL_EXECUTOR_H

// Searches PATH for 'command'. Returns a newly allocated full path (caller must free), or NULL if not found.
char *find_path(const char *command);

#endif
