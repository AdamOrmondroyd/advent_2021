#include <stdio.h>
#include <stdlib.h>

int step(int *x, int *y, int *vx, int *vy)
{
    *x += *vx;
    *y += *vy;
    *vx = (*vx - 1) * (*vx > 0) + (*vx + 1) * (*vx < 0);
    *vy -= 1;
    return 0;
}

int day17(char *filename)
{
    int x1, x2, y1, y2;
    FILE *file;

    file = fopen(filename, "r");

    if (file) {
        fscanf(file, "target area: x=%d..%d, y=%d..%d", &x1, &x2, &y1, &y2);

        // part a
        int vy_max = abs(y1) - 1;
        printf("max height %d\n", vy_max * (vy_max + 1) / 2);

        // part b
        int vy_min = y1;  // in one step, gets fired down and just clips the bottom
        // at least i have a search range now
        printf("vy = %d — %d\n", vy_min, vy_max);
        // x can be computed using sum of integers running backwards in time from its end point
        // oh well end point is then just sum — ah now i recognise the part a formula!
        // work out time when
        // min vx to search is when it just stops on the left
        // max vx is when one step just clips the right edge
        int day17b = 0;
        for (int vy = vy_min; vy <= vy_max; vy++) {
            int vx = x2;  // fastest possible is one step clips the right edge
            while (vx*(vx+1)/2 >= x1) {
                // run trajectory until either intersection or below bottom and going down
                int x = 0, y = 0, vxt = vx, vyt = vy;
                while ((x <= x2) && !((y<y1)&&(vyt<0))) {
                    step(&x, &y, &vxt, &vyt);
                    if ((x>=x1)&&(x<=x2)&&(y>=y1)&&(y<=y2)) {
                        day17b++;
                        break;
                    }
                }
                vx--;
            }
        }
        printf("day 17b: %d\n", day17b);
    } else {
        perror(filename);
        return 1;
    }

    fclose(file);
    return 0;
}

int main(int argc, char **argv)
{
    day17(argv[1]);
    return 0;
}
