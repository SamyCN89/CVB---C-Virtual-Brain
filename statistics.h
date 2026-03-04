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

//Libraries and macros

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#include "model_details.h" //provides the model specific definitions and details


#define SWAP(a,b) tempr=(a);(a)=(b);(b)=tempr

#define TOL_SPIKE 0.001
#define MAX_KINDS 1000

//Extern variables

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
extern int printout_resolution;


extern double *m; 
extern double *mdot;
extern double *mdotbis; // duplicated buffer needed by RK4
extern double *mbis;

extern double **dm; // here the second star is for the delay buffer
extern double **dmbis;












//Headers


void four1(double data[], unsigned long nn, int isign);
void realft(double data[], unsigned long n, int isign);
void twofft(double data1[], double data2[], double fft1[], double fft2[], unsigned long n);
void correl(double data1[], double data2[], unsigned long n, double ans[]);
