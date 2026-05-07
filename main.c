#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <time.h>

struct Drone {
    int id;
    float x;
    float y;
    float z;
};

#define N_DRONES 10000
#define ESPACE_MAX 1000.0f

static inline float distance_carree(const struct Drone *a, const struct Drone *b){
    float dx=a->x-b->x, dy=a->y-b->y, dz=a->z-b->z;
    return dx*dx+dy*dy+dz*dz;
}

static int comparateur_x(const void *p1, const void *p2){
    const struct Drone *d1=p1, *d2=p2;
    return (d1->x > d2->x) - (d1->x < d2->x);
}

static void initialiser_essaim(struct Drone *base,int n){
    struct Drone *ptr=base,*fin=base+n;
    int id=0;
    while(ptr!=fin){
        ptr->id=id++;
        ptr->x=((float)rand()/RAND_MAX)*ESPACE_MAX;
        ptr->y=((float)rand()/RAND_MAX)*ESPACE_MAX;
        ptr->z=((float)rand()/RAND_MAX)*ESPACE_MAX;
        ++ptr;
    }
}

static void trouver_paire_critique(struct Drone *base,int n,int *a,int *b,float *dist){
    qsort(base,n,sizeof(struct Drone),comparateur_x);
    float dmin=FLT_MAX;
    struct Drone *i=base,*end=base+n-1;
    while(i!=end){
        struct Drone *j=i+1;
        while(j<=end){
            float dx=j->x-i->x;
            if(dx*dx>=dmin) break;
            float d=distance_carree(i,j);
            if(d<dmin){
                dmin=d;
                *a=i-base;
                *b=j-base;
            }
            ++j;
        }
        ++i;
    }
    *dist=sqrtf(dmin);
}

int main(){
    srand(time(NULL));
    struct Drone *essaim=malloc(N_DRONES*sizeof(struct Drone));
    if(!essaim) return 1;
    initialiser_essaim(essaim,N_DRONES);
    int a,b; float d;
    trouver_paire_critique(essaim,N_DRONES,&a,&b,&d);
    printf("Distance: %f\n",d);
    free(essaim);
    return 0;
}