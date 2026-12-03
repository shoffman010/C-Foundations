#include "get_next_line.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static int stream_for(const char *text)
{
    int fds[2];
    size_t size = strlen(text);
    assert(pipe(fds) == 0);
    assert(write(fds[1], text, size) == (ssize_t)size);
    assert(close(fds[1]) == 0);
    return fds[0];
}

static void expect(int fd, const char *expected)
{
    char *line = get_next_line(fd);
    assert(line && strcmp(line, expected) == 0);
    free(line);
}

int main(void)
{
    int fd;

    assert(get_next_line(-1) == NULL);
    fd = stream_for("alpha\n\nomega");
    expect(fd, "alpha\n");
    expect(fd, "\n");
    expect(fd, "omega");
    assert(get_next_line(fd) == NULL);
    assert(get_next_line(fd) == NULL);
    assert(close(fd) == 0);
    fd = stream_for("");
    assert(get_next_line(fd) == NULL);
    assert(close(fd) == 0);
    printf("PASS: sequential lines, empty line, no final newline, EOF, "
        "empty input and invalid fd (BUFFER_SIZE=%d)\n", BUFFER_SIZE);
    return 0;
}
