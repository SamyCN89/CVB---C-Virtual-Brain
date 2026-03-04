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



#include "CVB.h" //specific headers


int main(int argc, char ** argv)
{
  
  //parse command line
  Parsecommandline(argc,argv);
  
  //initialize
  
  Initialize();
  SetModelDetails();
  
  //actually integrate and/or read precomputed traces
  
  Evolve(prestart, start, stop);

  //Final stats and reports

  FinalStats();

  return 1;

}



int Parsecommandline(int argc, char **argv)
     //get command line parameters
{
  char c;
  double A = 0.0;
  double B = 0.0;
  int bG_EE_flag=0;
  int bG_EI_flag=0;
  
  
  usrand(1);		

  
  while((c=getopt(argc, argv, "N:n:G:J:g:j:k:w:d:D:I:e:E:q:Q:t:T:S:p:Pv:s:Xx:y:z:a:b:hA:B:"))!=-1) {
      switch (c) {

      case 'N': //number of regions
	Nregions = atoi(optarg);
	break;
      case 'n': //number of populations per region
	Npops = atoi(optarg);
	break;
	

      //Global coupling strength scales for EE, EI
      case 'G':
	G_EE = atof(optarg);
	bG_EE = bG_EE_flag ? bG_EE : G_EE;
	break;
      case 'J':
	G_EI = atof(optarg);
	bG_EI = bG_EI_flag ? bG_EI : G_EI;
	break;
      case 'A':
      	bG_EE_flag++;
	bG_EE = atof(optarg);
	break;
      case 'B':
        bG_EI_flag++;
	bG_EI = atof(optarg);
	break;
	
      //Local coupling strength scales for EE, EI, IE, II
      case 'g':
	g_EE = atof(optarg);
	break;
      case 'j':
	g_EI = atof(optarg);
	break;
      case 'k':
	g_II = atof(optarg);
	break;
      case 'w':
	g_IE = atof(optarg);
	break;

	
      // specify delay scale of local and long-range connections
      case 'd':
	short_delay = atof(optarg);
	break;
      case 'D':
	long_delay = atof(optarg);
	break;


      // specify drive and special stimulation parameters	
      case 'I':
	average_current = atof(optarg);
	break;
      case 'e':
	localnoise = atof(optarg);
	break;
      case 'E':
	globalnoise = atof(optarg);
	break;
      case 'q':
	localtheta = atof(optarg);
	break;
      case 'Q':
	globaltheta = atof(optarg);
	break;

      case 'X':
	external_stimulation++;
	break;
      case 'x':
	external_stimulation_param1 = atof(optarg);
	break;
      case 'y':
	external_stimulation_param2 = atof(optarg);
	break;
      case 'z':
	ILGN = atof(optarg);
	break;
      case 'a':
	IHOR = atof(optarg);
	break;
      case 'b':
	ITD = atof(optarg);
	break;	
      // specify integration step, length to keep and how many transients to cut away
      case 't':
	transient_taus = atof(optarg);
	break;
      case 'T':
	integrate_taus = atof(optarg);
	break;
      case 'S':
	steps_per_tau = atoi(optarg);
	break;

      // Input output parameters 
      case 'p':
	printout_resolution = atoi(optarg);
	break;
      case 'P':
	print_LFPs++;
	break;
      case 'v':
	verbose = atoi(optarg);
	break;
      case 's':
	usrand(atoi(optarg));
	srand(atoi(optarg));
	break;

      case 'h':
      default:
	fprintf(stderr, "%s [options]\n"
		"\n"
		"\tMODEL PARAMETERS\n"
		"\t----------------\n"
		"\t-n <integer>\t number of populations within each region\n"
		"\t-N <integer>\t number of regions within the network\n"
		"\n"		
		"\t-g <float>\t local e-to-e coupling strength scale\n"	
		"\t-j <float>\t local e-to-i coupling strength scale\n"
		"\t-k <float>\t local i-to-i coupling strength scale\n"
	      	"\t-w <float>\t local i-to-e coupling strength scale\n"
		"\t\t NB: -g, -j, -k and -q arguments are scaled by local connectome" 
		"\n"		
		"\t-G <float>\t long-range e-to-e coupling strength scale\n"	
		"\t-J <float>\t long-range e-to-i coupling strength scale\n"
		"\t-d <float>\t shortest delay (usually local interactions, but not necessarily)\n"
		"\t-D <float>\t longest delay (the one for the longest ---or slowest--- fiber)\n"
		"\t\t NB: -G, -J, -d and -D arguments are scaled by long-range connectome" 
		"\n"
		"\t-I <float>\t Base-level of external drive\n"
		"\t-e <float>\t Strength of region-specific independent noise\n"
		"\t-E <float>\t Strength of region-shared noise\n"
		"\t-q <float>\t OU cutoff of region-specific independent noise\n"
		"\t-Q <float>\t OU cutoff of region-shared noise\n"
		"\n"
		"\t-X \t\t An external stimulation is applied (must be defined in a ad hoc function in model_details.c\n"
		"\t-x <float>\t can be used to pass a first optional argument to stimulator generator (to be defined by ad hoc function)\n"
		"\t-y <float>\t can be used to pass a second optional argument to stimulator generator (to be defined by ad hoc function)\n"
		"\t-z <float>\t can be used to pass a the input from LGN \n"
		"\t-a <float>\t can be used to pass a the input from HOR \n"
		"\t-b <float>\t can be used to pass a the input from TD \n"
		"\n\tINTEGRATION\n"
		"\t-----------\n"
		"\t-t <float>\t Skip <t> transient taus\n"
		"\t-T <float>\t Integrate and analyse over <t> taus\n"
		"\t-S <integer>\t Number of integration steps per tau\n"
		"\n\tOUTPUT\n"
		"\t------\n"
		"\t-p <integer>\t Print values every <p> time-steps in output files\n"
		"\t\t NB: put to zero if you don't want to print a rates file\n"
		"\t-P\t\t Print in addition to rates also the received currents\n"
		"\n\tOTHER\n"
		"\t\t-----\n"
		"\t-v <integer>\t Control verbosity of output (0 supersilent, 1 default, 2 print all)\n"
		"\t-s <integer>\t Set random generator seed (default 0 = use the clock)\n"
		"\t-h\t\t this help\n\n",argv[0]);

	exit(-1);
      }
  }
  

  N = Nregions*Npops;
  
  time_step = 1.0 / ((double) steps_per_tau);
  mindelay = (int) floor(short_delay / time_step);
  maxdelay = (int) floor(long_delay / time_step);
  start = 0;
  stop = (int) floor(integrate_taus / time_step);
  prestart = -((int) floor(transient_taus / time_step));
  
  
  
  A = (1/FH - 1/FL)/(TH-TL);
  B = (1/FH) - TH*A; 
  Theta_frequency = A / ((1.0 / external_stimulation_param2) - B);
  
  
  
  
  if (verbose){
    printf("Doing simulation with N=%d (overall %d pops), G=%f, J=%f, D=%f, d=%f(other parameters unprinted)\n",
	   Nregions, N, G_EE, G_EI, long_delay, short_delay);
    printf("Time step is %f (%d total steps + %d transient)\n",
	   time_step, stop, -prestart);
    fflush(stdout);
  }
  
  
  return 0;
}


void Initialize(void)
     //Initialize all, memory, parameters, variables and so on.
{
  
  int q = 0, t = 0;
  
  if (verbose){
    printf("Initializing memory...\n");
    fflush(stdout);
  }
  
  // Initialize files
  
  if (printout_resolution){
      rate_file = fopen("rates.tmp.output_cvb", "w+");
      if (print_LFPs)
	current_file = fopen("currents.tmp.output_cvb", "w+");
  }
      
  
  
  //Initialize geometry of connections
  
  coupling_strength = calloc(N+1, sizeof(double*));
  for (q = 1; q <= N; q++) {
     coupling_strength[q] = calloc(N+1, sizeof(double));
  }
  coupling_delay = calloc(N+1, sizeof(int*));
  for (q = 1; q <= N; q++) {
     coupling_delay[q] = calloc(N+1, sizeof(int));
  }

 
  recurrent_current = calloc(N+1, sizeof(double));
  remote_current = calloc(N+1, sizeof(double));
  external_current = calloc(N+1, sizeof(double));

  // Prepare a vector as long as Nregions to pass local parameters to be specified further
  // in model_details.c and used in ode.c
  RegionalParameters = calloc(Nregions+1, sizeof(double*));


  
  IsInhibitory = calloc(Npops+1, sizeof(int));
  IsFeedForwardSender = calloc(Npops+1, sizeof(int));
  IsFeedForwardReceiver = calloc(Npops+1, sizeof(int));
  IsFeedBackSender = calloc(Npops+1, sizeof(int));
  IsFeedBackReceiver = calloc(Npops+1, sizeof(int));
  
  LocalConnectome = calloc(Npops+1, sizeof(double*));
  for (q = 1; q <= Npops; q++) {
     LocalConnectome[q] = calloc(Npops+1, sizeof(double));
  }
  FeedForwardConnectome = calloc(Nregions+1, sizeof(double*));
  for (q = 1; q <= Nregions; q++) {
     FeedForwardConnectome[q] = calloc(Nregions+1, sizeof(double));
  }
  FeedBackConnectome = calloc(Nregions+1, sizeof(double*));
  for (q = 1; q <= Nregions; q++) {
     FeedBackConnectome[q] = calloc(Nregions+1, sizeof(double));
  }

  ConnectomeLengths = calloc(Nregions+1, sizeof(double*));
  for (q = 1; q <= Nregions; q++) {
     ConnectomeLengths[q] = calloc(Nregions+1, sizeof(double));
  }  

  
  

  //Initialize integrator
    
  m = calloc(N + 1, sizeof(double));
  mdot = calloc(N + 1, sizeof(double));
  mdotbis = calloc(N + 1, sizeof(double));
  mbis = calloc(N + 1, sizeof(double));

  //Initialize delay stacks to the longest possible delay

  dm = calloc(N + 1, sizeof(double*));
  dmbis = calloc(N + 1, sizeof(double*));
  for (q = 1; q <= N; q++) {
     dm[q] = calloc(maxdelay, sizeof(double));
     dmbis[q] = calloc(maxdelay, sizeof(double));
  }

  //Initialize noise currents
  
  if ((globalnoise > 0.0) || (localnoise > 0.0)){
    I_noise = calloc(N + 1, sizeof(double));
    I_noisebis = calloc(N + 1, sizeof(double));

    noisesigma = calloc(N + 1, sizeof(double));
    noisetheta = calloc(N + 1, sizeof(double));
  }

 
  
  
#define cA 1.00
  
  for (q = 1; q <= N; q++){
      m[q] = mbis[q] = cA*randreal();
      for (t = 0; t < maxdelay; t++)
	  dm[q][t] = dmbis[q][t] = m[q];
  }

    
  return;
  
}





//#####################################################################################################
//                                   OUTPUT STATS
//#####################################################################################################



void FinalStats(void)
{
  if (verbose){
    printf("Rates written in file rates.tmp.output_cvb\n");
    
    if (print_LFPs)
	printf("Currents written in file currents.tmp.output_cvb\n");
    
    fflush(stdout);
  }


  // This is the place where final reporting of eventual statistics computed by the code could be made


  
  return;
    
}
