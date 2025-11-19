#include <stdio.h>

#define LIM 10

// Simple enums for origin
typedef enum { NACIONAL, LIMITROFE, AMERICA, EUROPA } Origen;

float recargo(Origen o){
    switch(o){
        case LIMITROFE: return 1.18;
        case AMERICA: return 1.25;
        case EUROPA: return 1.28;
        case NACIONAL:
        default: return 1.10;
    }
}

typedef struct {
    char nombre[50];
    float valorHora;
    float sueldoBasico;
} Mecanico;

typedef struct {
    char nombre[50];
    float costoBase;
    Origen origen;
} Repuesto;

typedef struct {
    Mecanico *mec;
    Repuesto repuestos[LIM];
    int cantRepuestos;
    float horas;
} Reparacion;

float costoRepuestos(Reparacion *r){
    float total = 0;
    for(int i=0; i<r->cantRepuestos; i++){
        total += r->repuestos[i].costoBase * recargo(r->repuestos[i].origen);
    }
    return total;
}

float costoReparacion(Reparacion *r){
    float cRep = costoRepuestos(r);
    float cHoras = r->mec->valorHora * r->horas;
    float total = cRep + cHoras;
    total *= 1.30; // comisión 30%
    return total;
}

float sueldoMecanico(Mecanico *m, Reparacion reps[], int n){
    float totalHoras = 0;
    for(int i=0; i<n; i++){
        if(reps[i].mec == m){
            totalHoras += reps[i].horas * m->valorHora;
        }
    }
    return m->sueldoBasico + totalHoras;
}

int main(){
    Mecanico m1 = {"Carlos", 1500, 120000};
    Mecanico m2 = {"Juan", 1300, 110000};

    Repuesto r1 = {"Filtro Aceite", 8000, NACIONAL};
    Repuesto r2 = {"Pastillas Freno", 15000, EUROPA};
    Repuesto r3 = {"Bujía", 3000, AMERICA};

    Reparacion reps[2];

    reps[0].mec = &m1;
    reps[0].horas = 3;
    reps[0].cantRepuestos = 2;
    reps[0].repuestos[0] = r1;
    reps[0].repuestos[1] = r2;

    reps[1].mec = &m2;
    reps[1].horas = 2;
    reps[1].cantRepuestos = 1;
    reps[1].repuestos[0] = r3;

    float totalRep = 0;
    for(int i=0; i<2; i++){
        totalRep += costoRepuestos(&reps[i]);
    }

    int idxMax = 0;
    float maxCost = costoReparacion(&reps[0]);
    for(int i=1; i<2; i++){
        float c = costoReparacion(&reps[i]);
        if(c > maxCost){
            maxCost = c;
            idxMax = i;
        }
    }

    printf("Sueldo de %s: %.2f\n", m1.nombre, sueldoMecanico(&m1, reps, 2));
    printf("Sueldo de %s: %.2f\n", m2.nombre, sueldoMecanico(&m2, reps, 2));

    printf("Costo total repuestos del taller: %.2f\n", totalRep);

    printf("Reparación más cara: %.2f (mecánico: %s)\n",
        maxCost, reps[idxMax].mec->nombre);

    return 0;
}
