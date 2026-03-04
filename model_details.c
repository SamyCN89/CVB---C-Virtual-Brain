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

#include "model_details.h"




void DeclareInhibitory(void){
// Here you declare a vector of size Npops indicating as 1 the inhibitory pops within regions

  //int q = 0;

  // List here any population which is inhibitory and is thus scaled by inhibitory scales, e.g. ...


  // 2 regions models as in Battaglia et al. 2012
  //
  // No region is declared as inhibitory but a minus sign is put in local connectome before G_EE 

  
  // Model "à la Binzegger"
  
  IsInhibitory[2]++;
  IsInhibitory[4]++;
  IsInhibitory[6]++;
  IsInhibitory[8]++;

  return;



}

void SetLocalConnectome(void){
// Here you declare a matrix Npops x Npops of strengths of coupling between populations
// in a region. They can be absolute strenghts or be multiplied by the scaling factors
// provided as input

// e.g. ...


  // 2 regions models as in Battaglia et al. 2012
  
  //Npops = 1; //override any external settings 
  //LocalConnectome[1][1] = -1 * g_EE;

  
  // Model "à la Binzegger"

  //Npops = 8; //override any external settings  */
  LocalConnectome[1][1] = 21.6 * g_EE; // E-L23 to E-L23 */
  LocalConnectome[1][3] = 2.7 * g_EE; // E-L23 to E-L4 */
  LocalConnectome[1][5] = 3.6 * g_EE; // E-L23 to E-L5 */
  LocalConnectome[1][7] = 2.7 * g_EE; // E-L23 to E-L6 */
  LocalConnectome[3][1] = 5.4 * g_EE; // E-L4 to E-L23 */
  LocalConnectome[3][3] = 6.9 * g_EE; // E-L4 to E-L4 */
  LocalConnectome[3][5] = 1.1 * g_EE; // E-L4 to E-L5 */
  LocalConnectome[3][7] = 2.3 * g_EE; // E-L4 to E-L6 */
  LocalConnectome[5][1] = 2.6 * g_EE; // E-L5 to E-L23 */
  LocalConnectome[5][3] = 0.5 * g_EE; // E-L5 to E-L4 */
  LocalConnectome[5][5] = 0.9 * g_EE; // E-L5 to E-L5 */
  LocalConnectome[5][7] = 1.4 * g_EE; // E-L5 to E-L6 */
  LocalConnectome[7][1] = 0.8 * g_EE; // E-L6 to E-L23 */
  LocalConnectome[7][3] = 10.9 * g_EE; // E-L6 to E-L4 */
  LocalConnectome[7][5] = 0.5 * g_EE; // E-L6 to E-L5 */
  LocalConnectome[7][7] = 4.6 * g_EE; // E-L6 to E-L6 */

  LocalConnectome[1][2] = 19.6 * g_EI; // E-L23 to I-L23 */
  LocalConnectome[1][4] = 1.8 * g_EI; // E-L23 to I-L4 */
  LocalConnectome[1][6] = 2.8 * g_EI; // E-L23 to I-L5 */
  LocalConnectome[1][8] = 0.5 * g_EI; // E-L23 to I-L6 */
  LocalConnectome[3][2] = 4.9 * g_EI; // E-L4 to I-L23 */
  LocalConnectome[3][4] = 6.7 * g_EI; // E-L4 to I-L4 */
  LocalConnectome[3][6] = 0.8 * g_EI; // E-L4 to I-L5 */
  LocalConnectome[3][8] = 0.5 * g_EI; // E-L4 to I-L6 */
  LocalConnectome[5][2] = 2.4 * g_EI; // E-L5 to I-L23 */
  LocalConnectome[5][4] = 0.4 * g_EI; // E-L5 to I-L4 */
  LocalConnectome[5][6] = 0.8 * g_EI; // E-L5 to I-L5 */
  LocalConnectome[5][8] = 0.9 * g_EI; // E-L5 to I-L6 */
  LocalConnectome[7][2] = 0.8 * g_EI; // E-L6 to I-L23 */
  LocalConnectome[7][4] = 10.8 * g_EI; // E-L6 to I-L4 */
  LocalConnectome[7][6] = 0.3 * g_EI; // E-L6 to I-L5 */
  LocalConnectome[7][8] = 2.6 * g_EI; // E-L6 to I-L6   */
  
  LocalConnectome[2][1] = -27.8 * g_IE; // I-L23 to E-L23 */
  LocalConnectome[2][3] = -3.0 * g_IE; // I-L23 to E-L4 */
  LocalConnectome[2][5] = -1.4 * g_IE; // I-L23 to E-L5 */
  LocalConnectome[2][7] = -1.1 * g_IE; // I-L23 to E-L6 */
  LocalConnectome[4][1] = -1.6 * g_IE; // I-L4 to E-L23 */
  LocalConnectome[4][3] = -17.9 * g_IE; // I-L4 to E-L4 */
  LocalConnectome[4][5] = -0.6 * g_IE; // I-L4 to E-L5 */
  LocalConnectome[4][7] = -2.6 * g_IE; // I-L4 to E-L6 */
  LocalConnectome[6][1] = 0.0 * g_IE; // I-L5 to E-L23 */
  LocalConnectome[6][3] = -0.03 * g_IE; // I-L5 to E-L4 */
  LocalConnectome[6][5] = -0.7 * g_IE; // I-L5 to E-L5 */
  LocalConnectome[6][7] = -0.6 * g_IE; // I-L5 to E-L6 */
  LocalConnectome[8][1] = 0.0 * g_IE; // I-L6 to E-L23 */
  LocalConnectome[8][3] = 0.0 * g_IE; // I-L6 to E-L4 */
  LocalConnectome[8][5] = 0.0 * g_IE; // I-L6 to E-L5 */
  LocalConnectome[8][7] = 0.0 * g_IE; // I-L6 to E-L6 */

  LocalConnectome[2][2] = -29.2 * g_II; // I-L23 to I-L23 */
  LocalConnectome[2][4] = -2.2 * g_II; // I-L23 to I-L4 */
  LocalConnectome[2][6] = -0.8 * g_II; // I-L23 to I-L5 */
  LocalConnectome[2][8] = -0.2 * g_II; // I-L23 to I-L6 */
  LocalConnectome[4][2] = -1.7 * g_II; // I-L4 to I-L23 */
  LocalConnectome[4][4] = -19.4 * g_II; // I-L4 to I-L4 */
  LocalConnectome[4][6] = -0.3 * g_II; // I-L4 to I-L5 */
  LocalConnectome[4][8] = -0.1 * g_II; // I-L4 to I-L6 */
  LocalConnectome[6][2] = 0.0 * g_II; // I-L5 to I-L23 */
  LocalConnectome[6][4] = 0.0 * g_II; // I-L5 to I-L4 */
  LocalConnectome[6][6] = -0.7 * g_II; // I-L5 to I-L5 */
  LocalConnectome[6][8] = -0.3 * g_II; // I-L5 to I-L6 */
  LocalConnectome[8][2] = 0.0 * g_II; // I-L6 to I-L23 */
  LocalConnectome[8][4] = 0.0 * g_II; // I-L6 to I-L4 */
  LocalConnectome[8][6] = 0.0 * g_II; // I-L6 to I-L5 */
  LocalConnectome[8][8] = 0.0 * g_II; // I-L6 to I-L6  */


  return;
  
}




void SetModelHierarchy(void){
// Here you declare two matrices Nregions x Nregions of strengths of coupling between regions.
// The first is the feedforward coupling matrix: these weights will be addressed from the ff sender
// pops of region i to the ff receiver pops of region j
// The second is the feedback coupling matrix: these weights will be addressed from the fb sender
// pops of region i to the fb receiver pops of region j
// All these strengths are relative! They will be multiplied by the proper scaler in BuildFullConnectome()  


  // int q = 0, s = 0;
  
// e.g. ...

  
  // 2 regions models as in Battaglia et al. 2012
  
  //Nregions = 1; //override any external settings 
  //IsFeedForwardSender[1] = 1; // In this model every region has just one pop! So, trivial...
  //IsFeedForwardReceiver[1] = 1;
  //IsFeedBackSender[1] = 1;
  //IsFeedBackReceiver[1] = 1;

  //FeedForwardConnectome[1][2] = 1; // No multiplication by G_EE, will be done later
  //FeedForwardConnectome[2][1] = 0;
  //FeedBackConnectome[2][1] = 1; // No multiplication by G_EE, will be done later
  //FeedBackConnectome[1][2] = 0;
  // A simpler alternative could have been using justfeedforward connectome as we do in next example!

  

  // Connectome-based model with just one pop per region and symmetric, so no need to separate
  // explicitly ff and fb connectomes (here arbitrary numbers)

  /* Nregions = 40; //override any external settings  */
  /* IsFeedForwardSender[1] = 1; // In this model every region has just one pop! So, trivial... */
  /* IsFeedForwardReceiver[1] = 1; */

  /* FeedForwardConnectome[1][2] = 1; // No multiplication by G_EE, will be done later */
  /* FeedForwardConnectome[1][3] = 1.1; */
  /* // ... */
  /* FeedForwardConnectome[1][40] = 2.3; */
  /* FeedForwardConnectome[2][3] = 0.1; */
  /* // ... */
  /* FeedForwardConnectome[39][40] = 5.2; */

  /* for (q = 1; q < Nregions; q++) { */
  /*   for (s = q+1; s <= Nregions; s++) { */
  /*     FeedForwardConnectome[s][q] = FeedForwardConnectome[q][s]; */
  /*   } */
  /* } */



  // Model "à la Binzegger"
  
  /* Nregions = 40; //override any external settings  */
  //Npops = 8; //override any external settings  */
  IsFeedForwardSender[1]++; //E-L23 sends to... 
  IsFeedForwardReceiver[3]++; //E-L4 and... 
  IsFeedForwardReceiver[4]++; //... I-L4 
  
  IsFeedBackSender[5]++; //E-L5 sends to... 
  IsFeedBackReceiver[1]++; // ... E-L23, ... 
  IsFeedBackReceiver[2]++; // ... I-L23, ... 
  IsFeedBackReceiver[5]++; // ... E-L5 and... 
  IsFeedBackReceiver[6]++; // ... I-L5 

  FeedForwardConnectome[1][2] = 1; // No multiplication by G_EE or G_EI, will be done later */
  FeedForwardConnectome[2][1] = 0; // No multiplication by G_EE or G_EI, will be done later */
  /* FeedForwardConnectome[1][3] = 1.1; */
  /* // ... */
  /* FeedForwardConnectome[1][40] = 2.3; */
  /* FeedForwardConnectome[2][1] = 0.02; */
  /* FeedForwardConnectome[2][3] = 0.1; */
  
  /* // ... */
  /* FeedForwardConnectome[39][40] = 0.2; */
  /* FeedForwardConnectome[40][1] = 0; */
  /* //... */
  /* FeedForwardConnectome[40][39] = 0.05; // every region can send simultaneously ff-type or fb-type connections! */
  /*                                       // e.g. weighed by SLN ratios */

  FeedBackConnectome[1][2] = 0; // No multiplication by G_EE or G_EI, will be done later */
  FeedBackConnectome[2][1] = 1;
  /* FeedBackConnectome[1][3] = 0.0; */
  /* // ... */
  /* FeedBackConnectome[1][40] = 0.0; */
  /* FeedBackConnectome[2][1] = 1.5; */
  /* FeedBackConnectome[2][3] = 0.0; */
  
  /* // ... */
  /* FeedBackConnectome[39][40] = 0.1; */
  /* FeedBackConnectome[40][1] = 9.2; */
  /* //... */
  /* FeedBackConnectome[40][39] = 4.5; // every region can send simultaneously ff-type or fb-type connections! */
  /*                                   // e.g. weighed by SLN ratios */


    return;
  
}


void SetDelays(void){
// Here you declare relative lengths of different fiber tracts
// All these lenghts are relative! They will be multiplied by the proper scaler in BuildFullConnectome()
// (NB: ij and ji latencies can be set in principle different, however difference between
// latencies of ff and fb pathways when targeting different pops here not yet implemented)

  
  //int q = 0, s = 0;

  // e.g. ...

  
  // 2 regions models as in Battaglia et al. 2012

  	ConnectomeLengths[1][1] = 1; // No normalization between mindelay and maxdelay, will be done later
  // ConnectomeLengths[1][2] = 2; // Only thing matters are relations between delays
  // ConnectomeLengths[2][1] = 2;


  // Connectome-based model with more regions (here arbitrary numbers)

  /* for (q = 1; q <= Nregions; q++) { */
  /*   ConnectomeLengths[q][q] = 0.0; // Here we set all local latencies to a common value, but they could be different... */
  /* } */
  
  /* ConnectomeLengths[1][2] = 1.2; // No normalization between mindelay and maxdelay, will be done later */
  /* ConnectomeLengths[1][3] = 2.6; */
  /* // ... */
  /* ConnectomeLengths[7][28] = 10.2; */
  /* // ... */
  /* ConnectomeLengths[39][40] = 3.4; */

  
  /* for (q = 1; q < Nregions; q++) { // Here latency matrix is symm but not necessarily */
  /*   for (s = q+1; s <= Nregions; s++) { */
  /*     ConnectomeLengths[s][q] = ConnectomeLengths[q][s]; */
  /*   } */
  /* } */

  
    return;
  
}


void SetInputs(void){
// Here you set baseline and noisy inputs, possibly heterogeneous to the different regions

  int q = 0; 
  for (q = 1; q <= N; q++) {
 	   external_current[q] = average_current;

    if (localnoise > 0.0) {
      noisesigma[q] = localnoise; // all pops have similar noise parameters
      noisetheta[q] = localtheta;
    }
     
  }
  if (globalnoise > 0.0) {
    noisesigma[0] = globalnoise; // all pops have similar noise parameters
    noisetheta[0] = globaltheta;
  }
  
  // Add at wish shifts of drive to specific populations

  external_current[9] += 1.0 * IHOR; // IHOR to E-L23
  external_current[10] += 1.0 * IHOR; // IHOR to I-L23
  
  external_current[13] += 1.0 * ITD; // ITD to E-L5
  external_current[14] += 1.0 * ITD; // ITD to E-L5
  
  external_current[3] += 1.0 * ILGN; // ILGN to E-L4
  external_current[4] += 1.0 * ILGN; // ILGN to I-L4
  external_current[7] += 0.33 * ILGN; // ILGN to E-L6
  external_current[8] += 0.17 * ILGN; // ILGN to E-L4
    //external_current[15] += 6.1; // NB: addressing pops by global indexing up to N = Npops*Nregions
  // noisesigma[21] = 3*localnoise;
  // ...

  return;
  
}




void SetRegionalParameters(void){
// If needed here one could pass additional parameters heterogeneous across regions (e.g. time-constants, etc.)
// that go beyond couplings, latencies and drive

  //int nparams = 0;

  /* for (q = 1; q < Nregions; q++) { */
  /*   RegionaParameters[q] = calloc(nparams+1, sizeof(double)); */
  /* } */

  /* // Fill accordingly to nature of params to pass */
  /* RegionalParameters[1][1] = 1; */
  /* RegionalParameters[2][1] = 1.2; */
  /* // ... */
  /* RegionalParameters[40][1] = 5.0; */
  /* RegionalParameters[1][2] = -1.1; */
  /* // ... */

 return;
  
}


double ApplyExternalStimulation(int n, int time){
// Design a custom external stimulation function

  double Istim = 0.0;
  double A = 0.0;
  double freq = 0.0;
  double greekpi = 3.141592653589793;
  
  
  

  // The stimulation function can use externally provided params (via -x and -y) arguments that feed
  // into vars  external_stimulation_param1 and external_stimulation_param2;

  // You can give formula using any global var (e.g. time-step, integration time, etc.) and specifically the region for which
  // stim is evaluated (n, from 1 to N = Nregions*Npops) and the discrete integer time-stamp time at which the function is called
  
  
  A = external_stimulation_param1;
  freq = Theta_frequency;
  Istim = A * sin(2 * greekpi * freq * time * time_step);
  
  
  //ILGN = 2;
  //IHOR = 0;
  //ITD  = 0;
  
 return Istim;
  
}


double Model_StochasticDelayDifferentialEquation(double *R, double **dR, double *noise, int time, int n, int storeflag){
// These are the actual differential equations for the model

  double I = 0.0;
  int l = 0;
  int curd = 0, curdlink = 0, delaylink = 0;

  double Rdot = 0.0;

  // The entry in the delay buffers from 0 to (maxdelay-1) at which maxdelay is read
  curd= time % maxdelay; 

  
  // For both Battaglia et al. 2012 and model à la Binzegger, this reads as ...


  I = external_current[n];
  if (globalnoise > 0)
    I += noise[0];
  if (localnoise > 0)
    I += noise[n];

  if (external_stimulation){
    Istim = ApplyExternalStimulation(n, time);
    I += Istim;
  }

  // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
  // This is the place where one could add a dynamic external stimulation computed somewhere else, if any
  // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!


  //Add currents from local and remote neighbors
  for (l = 1; l <= N; l++){
    // find where to read delayed version
    delaylink = maxdelay - coupling_delay[l][n]; // the bigger the smaller is delay with respect to maxdelay
    curdlink = (curd + delaylink) % maxdelay; 
    I += coupling_strength[l][n] * dR[l][curdlink];
  }
  
  if (storeflag)	   	    
    if (print_LFPs)
      recurrent_current[n] = I; //choose here what to define as "LFP" (could be also another variable than "I"...)

  
  Rdot = -R[n] + TransferFunction(I);



  
  // ... it may be however a more complex model, where then the equation can be evaluated via a case syntax:

  /* switch (n) { */
  /* case 1: */
  /*   I = ...; */ 
  /*   Rdot = ... */
  /*   break; */
  /* case 2: */
  /*   I = ...; */
  /*   Rdot = ... */
  /*   break; */
  /*   // ... */
  /* case N: */
  /*   I = ...; */
  /*   Rdot = ...*/
  /*   break; */
  /* default: */
  /*   fprintf(stderr, "You should provide a variable number!"); */
  /*   break; */
  /* } */

  return Rdot;
  
}


double TransferFunction(double x){
// Threshold linear transfer function
// You can replace it with your own transfer function (e.g. sygmoid)

  
  double y;
  y = ( x < 0.) ? 0.0 : x;
  return y ;
}








// ---------------------------------------------------------------------------
// No need, in general, to modify what below, when creating your model!
// ---------------------------------------------------------------------------


void BuildFullConnectome(void){
// Here it takes all what have been written above and computes the big connectome matrices

  int q = 0, s = 0, w = 0, x = 0;
  double mind = 1000000000, maxd = -1000000000, del = 0;
  double A = 0.0, B = 0.0;
  int deltaD = 0, delay_to_write = 0;

  // STRENGTHS

  // Set first local entries strength: they can be copied as from SetLocalConnectome()
  for (q = 1; q <= Nregions; q++){
    for (w = 1; w <= Npops; w++){
      for (x = 1; x <= Npops; x++){
	coupling_strength[(q-1)*Npops + w][(q-1)*Npops + x] +=  LocalConnectome[w][x];
      }
    }
  }


  // Set then ff E to E
  for (w = 1; w <= Npops; w++){
    if (IsFeedForwardSender[w] == 1){
      for (x = 1; x <= Npops; x++){
	if (IsInhibitory[x] == 0){
	  if (IsFeedForwardReceiver[x] == 1){
	    for (q = 1; q <= Nregions; q++){
	      for (s = 1; s <= Nregions; s++){
		if (q != s){
		  coupling_strength[(q-1)*Npops + w][(s-1)*Npops + x] +=  FeedForwardConnectome[q][s] * G_EE;

		}
  //if (verbose) {
	//	      printf("EE, w = %d, x=%d, q=%d, s=%d...\n", w, x, q, s);
	//	      fflush(stdout);
	//	    }
	      }
	    }
	  }
	}
      }
    }
  }
  // Set ff E to I
  for (w = 1; w <= Npops; w++){
    if (IsFeedForwardSender[w] == 1){
      for (x = 1; x <= Npops; x++){
	if (IsInhibitory[x] == 1){
	  if (IsFeedForwardReceiver[x] == 1){
	    for (q = 1; q <= Nregions; q++){
	      for (s = 1; s <= Nregions; s++){
		if (q != s){
		  coupling_strength[(q-1)*Npops + w][(s-1)*Npops + x] +=  FeedForwardConnectome[q][s] * G_EI;
		}
	      }
	    }
//	  if (verbose) {
//		      printf("EI, w = %d, x=%d...\n", w, x);
//		      fflush(stdout);
//		    }
	  }
	}
      }
    }
  }  


  // Set then fb E to E
  for (w = 1; w <= Npops; w++){
    if (IsFeedBackSender[w] == 1){
      for (x = 1; x <= Npops; x++){
	if (IsInhibitory[x] == 0){
	  if (IsFeedBackReceiver[x] == 1){
	    for (q = 1; q <= Nregions; q++){
	      for (s = 1; s <= Nregions; s++){
		if (q != s){
		  coupling_strength[(q-1)*Npops + w][(s-1)*Npops + x] +=  FeedBackConnectome[q][s] * bG_EE;
		  //printf("here is the coupling %d\n", w);
		  //fflush(stdout);
		
		}
	      }
	    }
	  }
	}
      }
    }
  }
  // Set fb E to I
  for (w = 1; w <= Npops; w++){
    if (IsFeedBackSender[w] == 1){
      for (x = 1; x <= Npops; x++){
	if (IsInhibitory[x] == 1){
	  if (IsFeedBackReceiver[x] == 1){
	    for (q = 1; q <= Nregions; q++){
	      for (s = 1; s <= Nregions; s++){
		if (q != s){
		  coupling_strength[(q-1)*Npops + w][(s-1)*Npops + x] =  FeedBackConnectome[q][s] * bG_EI;
		}
	      }
	    }
	  }
	}
      }
    }
  }

    
  // DELAYS

  // find minimum and maximum delay
  for (q = 1; q <= Nregions; q++){
    for (s = 1; s <= Nregions; s++){
      del = ConnectomeLengths[q][s];
      if (del <= mind){
	mind = del;
      }
      if (del >= maxd){
	maxd = del;
      }	
    }
  }
    
  deltaD = maxd - mind;
  if (deltaD > 0)
    A = (maxdelay - mindelay)/(maxd-mind);
  else
    if (verbose) {
      printf("Careful, all connectome lengths are the same, using everywhere largest delay...\n");
      //printf(coupling_strength);
      fflush(stdout);
    }
  B = maxdelay - A*maxd;

  for (q = 1; q <= Nregions; q++) {
    for (s = 1; s <= Nregions; s++) {
      delay_to_write = (int) floor(A*ConnectomeLengths[q][s] + B);
      for (w = 1; w <= Npops; w++) {
	for (x = 1; x <= Npops; x++) {
	  coupling_delay[(q-1)*Npops + w][(s-1)*Npops + x] = delay_to_write;
	}
      }
    }
  }

    



  return;
  
}



void SetModelDetails(void){
// Called from main.c do all what needed to prepare the model for integration by Evolve in ode.c


  DeclareInhibitory();
  SetLocalConnectome();
  SetModelHierarchy();
  SetDelays();
  SetInputs();
  SetRegionalParameters();
  BuildFullConnectome();

  if (verbose){
    printf("Model connectome, drive and other parameters set!\n");
    fflush(stdout);
  }
  

  return;

}


