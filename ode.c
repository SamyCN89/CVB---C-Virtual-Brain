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


#include "ode.h"




void Evolve(int pre, int sta, int sto){
    
  int n, q = 0;
  int curd = 0;
  double huge = 0.0;
  int warning;
    
    
  if (verbose){
    printf("Evolving system from time 0.0 to time %f (%f transient time dropped)\n", 
	   sto*time_step, -pre*time_step);
    fflush(stdout);
  }


  // Initialize noise
  if ((globalnoise > 0.0) || (localnoise > 0.0)){
    for (q = 1; q <= N; q++) {
      I_noise[q] = NormalNoise(noisesigma[q]);
    }
    I_noise[0] = NormalNoise(noisesigma[0]);
  }
  
    
  huge = pow(10.,2);
    
  for(absolute_time = pre ; absolute_time < sto; absolute_time++) {

    // The entry in the delay buffers from 0 to (maxdelay-1) at which maxdelay is read
    curd = (absolute_time - pre) % maxdelay;

    // 	Calculate first Runge-Kutta step

    for (n = 1; n <= N; n++) {
	     
      mdot[n] = Model_StochasticDelayDifferentialEquation(m, dm, I_noise, absolute_time - pre, n, 1); // also store LFP

    }
	

    for(n = 1; n <= N; n++) {	    
      mbis[n] = m[n] + 0.5 * time_step * mdot[n];
      if (localnoise > 0.0){
	I_noisebis[n] = I_noise[n] - noisetheta[n]*I_noise[n]*0.5*time_step;
	I_noisebis[n] +=  NormalNoise(noisesigma[q])*sqrt(0.5*time_step);
      }	  
    }
    if (globalnoise > 0.0){
      I_noisebis[0] = I_noise[0] - noisetheta[0]*I_noise[0]*0.5*time_step;
      I_noisebis[0] +=  NormalNoise(noisesigma[0])*sqrt(0.5*time_step);
    }	  

	
    // Calculate second Runge-Kutta step
	
    for(n = 1; n <= N; n++) {
	    
      mdotbis[n] = Model_StochasticDelayDifferentialEquation(mbis, dmbis, I_noisebis, absolute_time - pre, n, 0); // don't store LFP
	    
    }
	
	
    for(n = 1; n <= N; n++) {

      // final evolution of dynamic vars
      m[n] += time_step * mdotbis[n];

      // final evolution of noise
      if (localnoise > 0.0){
	I_noise[n] = I_noisebis[n] - noisetheta[n]*I_noisebis[n]*0.5*time_step;
	I_noise[n] +=  NormalNoise(noisesigma[q])*sqrt(0.5*time_step);
      }	  
        
      // update the delayed stacks
      dm[n][curd] = m[n];
      dmbis[n][curd] = mbis[n];

    }
    if (globalnoise > 0.0){
      I_noise[0] = I_noisebis[0] - noisetheta[0]*I_noisebis[0]*0.5*time_step;
      I_noise[0] +=  NormalNoise(noisesigma[0])*sqrt(0.5*time_step);
    }	


    
	
    if (absolute_time > 0.0){
	    
	    
      if (printout_resolution){
	if(!(absolute_time % printout_resolution)) {
	  fflush(stdout);
	  fprintf(rate_file,"%.4f     ", absolute_time*time_step);
	  if (print_LFPs){
	    fprintf(current_file,"%.4f     %.4f        ", absolute_time*time_step, Istim);
	    if (globalnoise > 0.0)
	      fprintf(current_file,"%1.4e     ", I_noise[0]);
	  }
		    
	  for(n = 1; n <= N; n++){
	    fprintf(rate_file,"%1.4e     ", m[n]);
	    if (print_LFPs)
	      fprintf(current_file,"%1.4e     ", recurrent_current[n]);
	  }

	  fprintf(rate_file, "\n");
	  fflush(rate_file);
	  
	  if (print_LFPs){
	    fprintf(current_file, "\n");
	    fflush(current_file);
	  }

	  if (verbose > 1){
	    printf("%.4f     ", absolute_time*time_step);
		    
	    for(n = 1; n <= N; n++){
	      printf("%1.4e     ", m[n]);
	    }

	    printf("\n");
	    fflush(stdout);
	    
	  }
	  
	}	    
      }
    }
        
    //Test Rate Instability
	    
    warning = 0;
	    
    for (n = 1; n <= N; n++)
      if (m[n] > huge) {
	if (verbose)  
	  printf("***\nWARNING! Rate %d is exploding!\n***\n", n);
	warning++;
	exit(-1);
      }



    // This is the place where eventual statistics computed by custom code in statistics.c could be called
    
    
  }  
    
  return;
    
}

