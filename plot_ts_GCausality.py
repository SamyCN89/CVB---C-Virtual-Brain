#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Created on Wed May 19 13:46:01 2021

@author: samy
"""

import matplotlib.pyplot as plt
import numpy as np
import os
from scipy.signal import find_peaks
from scipy import signal
from spectral_connectivity import Multitaper, connectivity


Gp      = 1#.3131313131313131
DD      = 0.1

EE = 0.23
II = 1.2

TT      = 800
ppp     = 250#250

ILGN    = 2
IHOR    = 0
ITD     = 0

LN      = 0#0.1
GN      = 0.000#001
label           = ('E-L23','I-L23','E-L4', 'I-L4', 'E-L5', 'I-L5', 'E-L6', 'I-L6')

os.system('./CVB -N 2 -n 8 -G %s -J %s -d %s -D %s -t 1200 -T %s -S 10000 -s 0 -I 0.5 -e %s -E %s -g %s -j %s -k %s -w %s -z %s -a %s -b %s -p %s -v 2'%(Gp, Gp, DD, DD, TT, LN, GN, EE, EE, II, II, ILGN, IHOR, ITD, ppp)) # Run the simulation

def remove_nan(array1):
    nan_array = np.isnan(array1)
    not_nan_array =~ nan_array
    array2 = array1[not_nan_array]
    # print(array2)
    return array2     

def sup_deep(freq_pwr):
    average = np.zeros((2,2)) #averge in low frequency
    #Superficial to Superficial
    StoS = freq_pwr[:4,:4]
    average[0,0] = np.sum(StoS[StoS>0])/len(StoS[StoS>0])
    
    #Superficial to deep
    StoD = freq_pwr[:4,4:]
    average[0,1] = np.sum(StoD[StoD>0])/len(StoD[StoD>0])

    #Deep to Superficial
    DtoS = freq_pwr[4:,:4]
    average[1,0] = np.sum(DtoS[DtoS>0])/len(DtoS[DtoS>0])
    
    #Deep to Deep
    DtoD = np.sum(freq_pwr[4:,4:])
    average[1,1] = np.sum(DtoD[DtoD>0])/len(DtoD[DtoD>0])
    
    return average


def sup_deep_2col(freq_pwr):
    average = np.zeros((4,4)) #averge in low frequency
    #Superficial to Superficial
    StoS = freq_pwr[:4,:4]
    average[0,0] = np.sum(StoS[StoS>0])/len(StoS[StoS>0])
    
    #Superficial to deep
    StoD = freq_pwr[:4,4:]
    average[0,1] = np.sum(StoD[StoD>0])/len(StoD[StoD>0])

    #Deep to Superficial
    DtoS = freq_pwr[4:,:4]
    average[1,0] = np.sum(DtoS[DtoS>0])/len(DtoS[DtoS>0])
    
    #Deep to Deep
    DtoD = np.sum(freq_pwr[4:,4:])
    average[1,1] = np.sum(DtoD[DtoD>0])/len(DtoD[DtoD>0])
    
    return average


#%%
#Load data and normalize time series
data        = np.loadtxt('rates.tmp.output_cvb')
mean        = np.mean(data[:,1:], axis=0)
# ts_norm     = (data[:,1:] - mean)
ts_norm     = (data[:,1:])

#Figure time series
plt.figure(11)
plt.clf()
for i in range(4):
    # print('plot', 4*i+1, 4*i+2, 4*i+3, 4*i+4)
    # print('figure', 2*i, 2*i+1, 2*i+8, 2*i+9)
    plt.subplot(4,4,4*i+1)
    plt.plot(data[:,0], ts_norm[:,2*i],label=label[2*i], color='C2')
    plt.xlim(0,20)
    plt.legend(loc=1)

    plt.subplot(4,4,4*i+2)
    plt.plot(data[:,0], ts_norm[:,2*i+1],label=label[2*i+1], color='C3')
    plt.xlim(0,20)
    plt.legend(loc=1)

    plt.subplot(4,4,4*i+3)
    plt.plot(data[:,0], ts_norm[:,2*i+8],label=label[2*i], color='C2')  
    plt.xlim(0,20)
    plt.legend(loc=1)

    plt.subplot(4,4,4*i+4)
    plt.plot(data[:,0], ts_norm[:,2*i+9],label=label[2*i+1], color='C3')
    plt.xlim(0,20)
    plt.legend(loc=1)

plt.savefig('../fig/sgc/TimeSeries_GN=%s_EE=%s_II=%s_ILGN=%s_IHOR=%s_ITD=%s.png'%(GN, EE, II, ILGN, IHOR, ITD))

# print('Mean:\n', np.mean(data[:,1:], axis=0), '\nSTD:\n', np.std(data[:,1:], axis=0))

#%%
#Frequency analysis using spectral_connectivity module
m                           = Multitaper(ts_norm, sampling_frequency=10000/ppp, time_halfbandwidth_product=5)
c                           = connectivity.Connectivity(fourier_coefficients=m.fft(), frequencies=m.frequencies, time=m.time)
pairwise_spectral_granger   = c.pairwise_spectral_granger_prediction()[0]
Power                       = c.power()[0] 

#%%

thr             = 2.1
low_freq        = np.where(c.frequencies<thr)[0]
high_freq       = np.where(c.frequencies>thr)[0]
freqs           = (low_freq, high_freq)

freqs_label = ('lowspec', 'highspec')
# for idx, frx in enumerate(freqs):
#     for xx in range(8):
#         for yy in range(8):
        
#             plt.figure(14)
#             plt.clf()
#             x1              = xx
#             x2              = yy
            
#             sgc_pwr1to2     = Power[:,x1]*pairwise_spectral_granger[:,x2,x1]
#             sgc_pwr2to1     = Power[:,x2]*pairwise_spectral_granger[:,x1,x2]
#             norm_sgc        = pairwise_spectral_granger[:,x2,x1]-pairwise_spectral_granger[:,x1,x2]
            
#             # low_freq = np.where(c.frequencies<thr)[0]
            
            
#             plt.subplot(221)
#             plt.plot(c.frequencies, Power[:,x1], label = label[x1])
#             plt.plot(c.frequencies[frx], Power[frx,x1], label = '%s low freq'%label[x1])
#             plt.plot(c.frequencies, Power[:,x2], label = label[x2])
#             plt.plot(c.frequencies[frx], Power[frx,x2], label = '%s low freq'%label[x2])
            
#             plt.xlim(-1,10)
#             plt.legend()
#             plt.xlabel('frequency [Hz]')
#             plt.ylabel('PSD [V**2/Hz]')
            
#             plt.subplot(222)
#             # plt.title('')
#             plt.title('%s->%s'%(label[x1], label[x2]))
#             plt.plot(c.frequencies, sgc_pwr1to2)
#             plt.plot(c.frequencies[frx], sgc_pwr1to2[frx])
#             plt.xlim([0,10])
#             plt.xlabel('frequency [Hz]')# plt.ylim(0,1.5*10e-5)
#             plt.ylabel('PSD [V**2/Hz]')
#             # print(np.sum(sgc_pwr1to2[frx]),np.sum(sgc_pwr1to2)) 
            
#             plt.subplot(223)
#             plt.title(r'$\Delta$(x1->x2, x2->x1)')
#             plt.plot(c.frequencies, norm_sgc)
#             plt.xlim([0,10])
#             plt.xlabel('frequency [Hz]')
            
#             plt.subplot(224)
#             plt.title('%s->%s'%(label[x2], label[x1]))
#             plt.plot(c.frequencies, sgc_pwr2to1)
#             plt.plot(c.frequencies[frx], sgc_pwr2to1[frx])
#             plt.xlim([0,10])
#             plt.xlabel('frequency [Hz]')
#             plt.ylabel('PSD [V**2/Hz]')
#             plt.savefig('../fig/sgc/sgc_pairwise/SGC_%s_%s_%s_GN=%s_EE=%s_II=%s_ILGN=%s_IHOR=%s_ITD=%s.png'%(freqs_label[idx],label[x1], label[x2], GN, EE, II, ILGN, IHOR, ITD))

#%%
#Spectral Granger Causality in High and Low range
lowfreq_pwr = np.zeros((16, 16)) 
highfreq_pwr = np.zeros((16, 16)) 
totalfreq_pwr = np.zeros((16, 16))
for xx in range(16):
    for yy in range(16):
    
        x1 = xx
        x2 = yy
        
        sgc_pwr1to2 = Power[:,x1]*pairwise_spectral_granger[:,x2,x1] #Power from x1 to x2
        
        
        #Low and high all values of Spectrum Granger Causality multiplied by power
        low_freq_gcr = sgc_pwr1to2[low_freq]
        high_freq_gcr = sgc_pwr1to2[high_freq]
        
        #Sum of all the values
        lowfreq_pwr[x1,x2] = np.sum(remove_nan(low_freq_gcr))
        highfreq_pwr[x1,x2] = np.sum(remove_nan(high_freq_gcr))
        totalfreq_pwr[x1, x2] = np.sum(remove_nan(sgc_pwr1to2))
        

        print(lowfreq_pwr[x1,x2], highfreq_pwr[x1,x2], totalfreq_pwr[x1,x2], x1,x2)#, np.sum(sgc_pwr1to2_notnan[high_freq]), np.sum(sgc_pwr1to2_notnan))
        

#%%
#Reduction to Superficial-Deep Layers

#Cortical column 1
avr_lowfreq_pwr_col1 = sup_deep(lowfreq_pwr[8:,8:])
avr_highfreq_pwr_col1 = sup_deep(highfreq_pwr[8:,8:]) #averge in high frequency
avr_totalfreq_pwr_col1 = sup_deep(totalfreq_pwr[8:,8:]) #averge in total frequency

#Cortical column 2
avr_lowfreq_pwr_col2 = sup_deep(lowfreq_pwr[:8,:8])
avr_highfreq_pwr_col2 = sup_deep(highfreq_pwr[:8,:8]) #averge in high frequency
avr_totalfreq_pwr_col2 = sup_deep(totalfreq_pwr[:8,:8]) #averge in total frequency

label_short = ('Superficial', 'Deep')

#%%
#Plot all the layers SGC
plt.figure(17)
plt.clf()
plt.subplot(131)
plt.title('Low freq SGC power')
plt.imshow(np.log10(lowfreq_pwr), aspect='auto')
plt.xticks(np.arange(8),label)
plt.yticks(np.arange(8),label)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()

plt.subplot(132)
plt.title('High freq SGC power')
plt.imshow(np.log10(highfreq_pwr), aspect='auto')
plt.xticks(np.arange(8),label)
plt.yticks(np.arange(8),label)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()

plt.subplot(133)
plt.title('Total freq SGC power')
# plt.imshow(np.log10(avr_totalfreq_pwr))
plt.imshow(np.log10(totalfreq_pwr), aspect='auto')
plt.colorbar()
plt.xticks(np.arange(8),label)
plt.yticks(np.arange(8),label)
plt.ylabel('From')
plt.xlabel('To')
# plt.savefig('../fig/sgc/SGC_Total_version_GN=%s_EE=%s_II=%s_ILGN=%s_IHOR=%s_ITD=%s.png'%(GN, EE, II, ILGN, IHOR, ITD))

#%%
cmin = -1.5
cmax = 0.9

plt.figure(18)
plt.clf()
plt.subplot(231)
plt.title('Low freq SGC power')
plt.imshow(np.log10(avr_lowfreq_pwr_col1), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
plt.clim(cmin,cmax)

plt.subplot(232)
plt.title('High freq SGC power')
plt.imshow(np.log10(avr_highfreq_pwr_col1), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
plt.clim(cmin,cmax)

plt.subplot(233)
plt.title('Total freq SGC power')
plt.imshow(np.log10(avr_totalfreq_pwr_col1), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
plt.clim(cmin,cmax)


plt.subplot(234)
plt.title('Low freq SGC power')
plt.imshow(np.log10(avr_lowfreq_pwr_col2), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
plt.clim(cmin,cmax)

plt.subplot(235)
plt.title('High freq SGC power')
plt.imshow(np.log10(avr_highfreq_pwr_col2), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
plt.clim(cmin,cmax)

plt.subplot(236)
plt.title('Total freq SGC power')
plt.imshow(np.log10(avr_totalfreq_pwr_col2), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
plt.clim(cmin,cmax)

# plt.savefig('../fig/sgc/SGC_Reduced_version_GN=%s_EE=%s_II=%s_ILGN=%s_IHOR=%s_ITD=%s.png'%(GN, EE, II, ILGN, IHOR, ITD))
#%%