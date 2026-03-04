#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Created on Wed Apr 14 12:37:18 2021

@author: samy
"""

import matplotlib.pyplot as plt
import numpy as np
import os
from scipy.signal import find_peaks
from scipy import signal
from spectral_connectivity import Multitaper, connectivity


Gp = 0#1.3131313131313131
# T = 20
DD = 0.1
EE = 0.23
II = 1.2


ppp=250#250
ILGN = 2
IHOR = 0
ITD = 0

os.system('./CVB -N 1 -n 8 -d %s -D %s -t 2000 -T 2000 -S 10000 -s 0 -I 0.5 -g %s -j %s -k %s -w %s -z %s -a %s -b %s -p %s'%(DD, DD, EE, EE, II, II, ILGN, IHOR, ITD, ppp)) # Run the simulation

# os.system('./CVB -N 2 -n 1 -d %s -D %s -t 200 -T 20 -S 10000 -s 0 -I 0.5 -g %s -j %s -k %s -w %s -z %s -a %s -b %s -p %s'%(DD, DD, EE, EE, II, II, ILGN, IHOR, ITD, ppp)) # Run the simulation

# os.system('./CVB -N 1 -n 8 -d 1 -D 1 -G %s -t 1000 -T %s -S 1000 -s 0 -I 1 -g -0.10'%(Gp,T)) # Run the simulation

#%%
data = np.loadtxt('rates.tmp.output_cvb')
# current = np.loadtxt('currents.tmp.output_cvb')

print(np.shape(data))
mean = np.mean(data[:,1:], axis=0)
ts_norm  = (data[:,1:] - mean)

plt.figure(11)
plt.clf()
for i in range(4):
    # print(i)
    plt.subplot(4,2,2*i+1)
    print(2*i+1,2*i+2)
    plt.plot(data[:,0], data[:,2*i+1],label='E', color='C2')
    # plt.plot(data[:,0], data[:,2*i+2], label='I', color='C3')
    plt.xlim(0,100)
    plt.legend(loc=1)

    plt.subplot(4,2,2*i+2)
    plt.plot(data[:,0], data[:,2*i+2], label='I', color='C3')
    plt.xlim(0,100)
    plt.legend(loc=1)

print(np.mean(data[:,1:], axis=0), '\n', np.std(data[:,1:], axis=0))
#%%

m = Multitaper(ts_norm, sampling_frequency=10000/ppp, time_halfbandwidth_product=10)
c = connectivity.Connectivity(fourier_coefficients=m.fft(), frequencies=m.frequencies, time=m.time)
pairwise_spectral_granger = c.pairwise_spectral_granger_prediction()[0]
Power = c.power()[0] 

#%%

thr = 1.8
label = ('E-L23','I-L23','E-L4', 'I-L4', 'E-L5', 'I-L5', 'E-L6', 'I-L6')
low_freq = np.where(c.frequencies<thr)[0]
high_freq = np.where(c.frequencies>thr)[0]
freqs = (low_freq, high_freq  )

freqs_label = ('lowspec', 'highspec')
for idx, frx in enumerate(freqs):
    for xx in range(8):
        for yy in range(8):
        
            # plt.figure(14)
            # plt.clf()
            x1 = xx
            x2 = yy
            
            sgc_pwr1to2 = Power[:,x1]*pairwise_spectral_granger[:,x2,x1]
            sgc_pwr2to1 = Power[:,x2]*pairwise_spectral_granger[:,x1,x2]
            norm_sgc = pairwise_spectral_granger[:,x2,x1]-pairwise_spectral_granger[:,x1,x2]
            
            # low_freq = np.where(c.frequencies<thr)[0]
            
            
            # plt.subplot(221)
            # plt.plot(c.frequencies, Power[:,x1], label=label[x1])
            # plt.plot(c.frequencies[frx], Power[frx,x1], label='%s low freq'%label[x1])
            # plt.plot(c.frequencies, Power[:,x2], label=label[x2])
            # plt.plot(c.frequencies[frx], Power[frx,x2], label='%s low freq'%label[x2])
            
            # plt.xlim(-1,10)
            # plt.legend()
            # plt.xlabel('frequency [Hz]')
            # plt.ylabel('PSD [V**2/Hz]')
            
            # plt.subplot(222)
            # # plt.title('')
            # plt.title('%s->%s'%(label[x1], label[x2]))
            # plt.plot(c.frequencies, sgc_pwr1to2)
            # plt.plot(c.frequencies[frx], sgc_pwr1to2[frx])
            # plt.xlim([0,10])
            # plt.xlabel('frequency [Hz]')# plt.ylim(0,1.5*10e-5)
            # plt.ylabel('PSD [V**2/Hz]')
            # # print(np.sum(sgc_pwr1to2[frx]),np.sum(sgc_pwr1to2)) 
            
            # plt.subplot(223)
            # plt.title(r'$\Delta$(x1->x2, x2->x1)')
            # plt.plot(c.frequencies, norm_sgc)
            # plt.xlim([0,10])
            # plt.xlabel('frequency [Hz]')
            
            # plt.subplot(224)
            # plt.title('%s->%s'%(label[x2], label[x1]))
            # plt.plot(c.frequencies, sgc_pwr2to1)
            # plt.plot(c.frequencies[frx], sgc_pwr2to1[frx])
            # plt.xlim([0,10])
            # plt.xlabel('frequency [Hz]')
            # plt.ylabel('PSD [V**2/Hz]')
            # plt.savefig('../fig/sgc/SGC_%s_%s_%s'%(freqs_label[idx],label[x1], label[x2]))



# plt.semilogy(c.frequencies, c.power().squeeze())
# plt.plot(pairwise_spectral_granger[:,0,0])
# plt.plot(c.frequencies,Power[:,6])
# plt.plot(c.frequencies, granger_sp[0,:,2,0], label='y->x', alpha=0.5)

#%%

def remove_nan(array1):
    nan_array = np.isnan(array1)
    not_nan_array =~ nan_array
    array2 = array1[not_nan_array]
    # print(array2)
    return array2
array1 = np. array([np.nan, 1, 2])
print(np.sum(remove_nan(pairwise_spectral_granger[:,0,1])))
sgc_pwr1to2 = Power[:,x1]*pairwise_spectral_granger[:,x2,x1]

#%%
# for idx, frx in enumerate(freqs):
lowfreq_pwr = np.zeros((8,8)) 
highfreq_pwr = np.zeros((8,8)) 
totalfreq_pwr = np.zeros((8,8))
for xx in range(8):
    for yy in range(8):
    
        # plt.figure(14)
        # plt.clf()
        x1 = xx
        x2 = yy
        
        sgc_pwr1to2 = Power[:,x1]*pairwise_spectral_granger[:,x2,x1]
        
        
        low_freq_gcr = sgc_pwr1to2[low_freq]
        high_freq_gcr = sgc_pwr1to2[high_freq]
        
        lowfreq_pwr[x1,x2] = np.sum(remove_nan(low_freq_gcr))
        highfreq_pwr[x1,x2] = np.sum(remove_nan(high_freq_gcr))
        totalfreq_pwr[x1, x2] = np.sum(remove_nan(sgc_pwr1to2))
        
        # print(np.sum(Power[low_freq,x1]), np.sum(Power[high_freq,x1]), np.sum(Power[:,x1]))

        print(lowfreq_pwr[x1,x2], highfreq_pwr[x1,x2], totalfreq_pwr[x1,x2], x1,x2)#, np.sum(sgc_pwr1to2_notnan[high_freq]), np.sum(sgc_pwr1to2_notnan))
        # if sgc_pwr1to2_notnan==[]:
        #     print('here', x1, x2, sgc_pwr1to2_notnan)
        # else:
        
        # norm_sgc = pairwise_spectral_granger[:,x2,x1]-pairwise_spectral_granger[:,x1,x2]
        # low_freq_pow = Power[frx,x1]
        
        
        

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
        

avr_lowfreq_pwr = sup_deep(lowfreq_pwr)
avr_highfreq_pwr = sup_deep(highfreq_pwr) #averge in high frequency
avr_totalfreq_pwr = sup_deep(totalfreq_pwr) #averge in total frequency
#%%
label_short = ('Superficial', 'Deep')
plt.figure(17)
plt.clf()
plt.subplot(131)
plt.title('Low freq SGC power')
# plt.imshow(np.log10(lowfreq_pwr[:4,4:]))
plt.imshow(np.log10(avr_lowfreq_pwr), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short, rotation=90)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
# plt.tight_layout()
# plt.clim(-1.6,-0.2)
# plt.savefig('../fig/sgc/SGC_Low.png')


# plt.figure(18)
# plt.clf()
plt.subplot(132)
plt.title('High freq SGC power')
plt.imshow(np.log10(avr_highfreq_pwr), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short, rotation=90)

# plt.imshow(np.log10(highfreq_pwr))
# plt.xticks(np.arange(8),label)
# plt.yticks(np.arange(8),label)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
# plt.clim(-1.6,-0.2)
plt.savefig('../fig/sgc/SGC_High.png')


# plt.figure(19)
# plt.clf()
plt.subplot(133)
plt.title('Total freq SGC power')
plt.imshow(np.log10(avr_totalfreq_pwr), aspect='auto')
plt.xticks(np.arange(2),label_short)
plt.yticks(np.arange(2),label_short, rotation=90)
plt.ylabel('From')
plt.xlabel('To')
plt.colorbar()
# plt.clim(-1.6,-0.2)
plt.savefig('../fig/sgc/SGC_Total.png')
