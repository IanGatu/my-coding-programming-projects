#include <stdio.h>
#include <string.h>

struct Patient {
    int patient_id;
    char name[50];
    int age;
    float weight;
    int is_discharged;
    int has_parental_consent;
};
struct Patient {
    int patient_id;
    char name[50];
    int age;
    float weight;
    int is_discharged;
    int has_parental_consent;
};

int is_eligible_for_surgery(struct Patient p) {
    if ((p.age >= 18 || (p.age < 18 && p.has_parental_consent == 1)) && p.weight >= 50.0)
        return 1;
    else
        return 0;
}
int is_eligible_for_surgery(struct Patient *p) {
    if ((p->age >= 18 || (p->age < 18 && p->has_parental_consent == 1)) && p->weight >= 50.0)
        return 1;
    else
        return 0;
}
int main(){
    
}

