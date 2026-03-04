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

TT      = 20
ppp     = 250#250

ILGN    = 2
IHOR    = 0
ITD     = 0

LN      = 0#0.1
GN      = 0.000#001
label           = ('E-L23','I-L23','E-L4', 'I-L4', 'E-L5', 'I-L5', 'E-L6', 'I-L6')

os.system('./CVB -N 2 -n 8 -G %s -J %s -d %s -D %s -t 170 -T %s -S 10000 -s 0 -I 0.5 -e %s -E %s -g %s -j %s -k %s -w %s -z %s -a %s -b %s -p %s -v 0'%(Gp, Gp, DD, DD, TT, LN, GN, EE, EE, II, II, ILGN, IHOR, ITD, ppp)) # Run the simulation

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

# plt.savefig('../fig/sgc/TimeSeries_GN=%s_EE=%s_II=%s_ILGN=%s_IHOR=%s_ITD=%s.png'%(GN, EE, II, ILGN, IHOR, ITD))
