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

extern int Nregions;
extern int Npops;
extern int N;
extern int steps_per_tau;
extern double time_step;
extern int absolute_time;
extern int start;
extern int prestart;
extern int stop;

extern double **coupling_strength;
extern int **coupling_delay;

extern double G_EE; // strength scale parameters for long-range fibers
extern double G_EI;
extern double bG_EE; // strength scale parameters for long-range fibers
extern double bG_EI;
extern int maxdelay;

extern double g_EE; // strength scale parameters for local connectivity
extern double g_EI;
extern double g_IE;
extern double g_II;
extern int mindelay;

extern double *external_current;
extern double *recurrent_current;
extern double average_current;

extern double localnoise;
extern double globalnoise;
extern double localtheta;
extern double globaltheta;
extern double *noisesigma;
extern double *noisetheta;

extern int *IsInhibitory;
extern int *IsFeedForwardSender;
extern int *IsFeedForwardReceiver;
extern int *IsFeedBackSender;
extern int *IsFeedBackReceiver;
extern double **LocalConnectome;
extern double **FeedForwardConnectome;
extern double **FeedBackConnectome;
extern double **ConnectomeLengths;

extern double **RegionalParameters;

extern int verbose;
extern int print_LFPs;

extern int external_stimulation;
extern double external_stimulation_param1;
extern double external_stimulation_param2;

extern double ILGN;
extern double IHOR;
extern double ITD;

extern double Istim;
extern double Theta_frequency;


void SetModelDetails(void);
void SetRegionalParameters(void);
void SetDelays(void);
void BuildFullConnectome(void);
void SetInputs(void);  
void SetModelHierarchy(void);
void SetLocalConnectome(void);
void DeclareInhibitory(void);

double ApplyExternalStimulation(int n, int time);


double Model_StochasticDelayDifferentialEquation(double *R, double **dR, double *noise, int time, int n, int storeflag);
double TransferFunction(double x);


