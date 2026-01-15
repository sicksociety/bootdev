#include <stdio.h>
#include "exercise.h"

void printMessageOne(void) {
    const char* message = "Dark mode?\n";
    printStackPointerDiff();
    printf("%s", message);
}

void printMessageTwo(void) {
    const char* message = "More like...\n";
    printStackPointerDiff();
    printf("%s", message);
}

void printMessageThree(void) {
    const char* message = "dark roast.\n";
    printStackPointerDiff();
    printf("%s", message);
}

// -----------------------------------------
// Helper function (don't modify)

void printStackPointerDiff(void) {
    static void* last_sp = NULL;
    void* current_sp;
    current_sp = __builtin_frame_address(0);
    long diff = (char*)last_sp - (char*)current_sp;
    if (last_sp == NULL) {
        last_sp = current_sp;
        diff = 0;
    }
    printf("---------------------------------\n");
    printf("Stack pointer offset: %ld bytes\n", diff);
    printf("---------------------------------\n");
}
