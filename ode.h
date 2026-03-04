/*
    Copyright 2021 Demian Battaglia, Sophie Benitez-Stulz, Samy Castro Novoa
                   
    This file is part of CVB (C Virtual Brain).

    CVB is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or 
    (at your option) any later version.

    CVB is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with CVB; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
*/

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#include "random.h"
#include "statistics.h"
#include "model_details.h" //provides the model specific definitions and details


extern int Nregions;
extern int Npops;
extern int N;
extern int steps_per_tau;
extern double time_step;
extern int absolute_time;
extern int start;
extern int prestart;
extern int stop;
extern int maxdelay;

extern double *m; 
extern double *mdot;
extern double *mdotbis; // duplicated buffer needed by RK4
extern double *mbis;

extern double **dm; // here the second star is for the delay buffer
extern double **dmbis;

extern double localnoise;
extern double globalnoise;
extern double localtheta;
extern double globaltheta;
extern double *noisesigma;
extern double *noisetheta;
extern double *recurrent_current;
extern double *external_current;
extern double *I_noise;
extern double *I_noisebis;
extern double Istim;


extern double **RegionalParameters;

extern int printout_resolution;
extern int print_LFPs;
extern int verbose;

extern FILE *current_file;
extern FILE *rate_file;


void Evolve(int pre, int sta, int sto);
