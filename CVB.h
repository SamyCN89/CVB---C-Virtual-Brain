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

//Standard and routine libraries

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

//Additional libraries

#include "random.h" //provides a good random generator
#include "ode.h" //provides several ode integrator functions
#include "model_details.h" //provides the model specific definitions and details
#include "statistics.h"

//main parameters (and their default values)

int Nregions = 1;
int Npops = 1;
int N = 1;
double transient_taus = 0.0;
double integrate_taus = 100.0;
int steps_per_tau = 10000;
double time_step = 0.01;
int absolute_time = 0;
int start = 0;
int prestart = 0;
int stop = 1000000;


//dealing with local and global couplings

double **coupling_strength = NULL; //The network absolute weights
int **coupling_delay = NULL; //The network absolute latencies

double G_EE = 0.0; // strength scale parameters for long-range fibers
double G_EI = 0.0;
double bG_EE = 0.0; // strength scale parameters for long-range fibers
double bG_EI = 0.0;
double long_delay = 0.0; // delay parameter for long-range fibers
int maxdelay = 0;

double g_EE = 0.0; // strength scale parameters for local connectivity
double g_EI = 0.0;
double g_IE = 0.0;
double g_II = 0.0;
double short_delay = 0.0; // delay parameter for fibers
int mindelay = 0;


// dealing with model definition

int *IsInhibitory = NULL;
int *IsFeedForwardSender = NULL;
int *IsFeedForwardReceiver = NULL;
int *IsFeedBackSender = NULL;
int *IsFeedBackReceiver = NULL;
double **LocalConnectome = NULL;
double **FeedForwardConnectome = NULL;
double **FeedBackConnectome = NULL;
double **ConnectomeLengths = NULL;
double **RegionalParameters = NULL;


double FH = 100.0;
double FL = 40.0;
//double TH = 3.7683783783783786;
//double TL = 4.928571428571428;
double TH = 3.836 *3.0;
double TL = 4.969 *3.0;
double Theta_frequency = 0.0;
double Istim = 0.0;

//dealing with integration

//--> all degrees of freedom (local and regional) are stocked into a m variable of size

double *m = NULL; 
double *mdot = NULL;
double *mdotbis = NULL; // duplicated buffer needed by RK4
double *mbis = NULL;

double **dm = NULL; // here the second star is for the delay buffer
double **dmbis = NULL;



//dealing with stimuli

double average_current = 0.0;
double localnoise = 0.0;
double globalnoise = 0.0;
double localtheta = 0.0;
double globaltheta = 0.0;
double *noisesigma = NULL;
double *noisetheta = NULL;


double *recurrent_current = NULL;
double *remote_current = NULL;
double *external_current = NULL;

double *I_noise = NULL;
double *I_noisebis = NULL;

int external_stimulation = 0;
double external_stimulation_param1 = 0.0;
double external_stimulation_param2 = 0.0;

double ILGN = 0.0;
double IHOR = 0.0;
double ITD = 0.0;



// I/O flags & options

int printout_resolution = 1;
int print_LFPs = 0;
int verbose = 1;

FILE *current_file = NULL;
FILE *rate_file = NULL;



//Function prototypes

int Parsecommandline(int argc, char **argv);
void Initialize(void);
void FinalStats(void);
int bits_needed_for(int x);
