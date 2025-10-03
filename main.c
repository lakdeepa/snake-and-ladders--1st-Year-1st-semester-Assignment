#include "type.h"

int main(){

    // Set the seed
    srand(getSeed());
    freopen("log.txt", "w", stdout); 
    play();
    fclose(stdout);

    return 0;
}