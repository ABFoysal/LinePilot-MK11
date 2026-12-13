import numpy as np
import matplotlib.pyplot as plt
t,e,l,r=np.loadtxt('Results/response.csv',delimiter=',',skiprows=1).T
fig,axes=plt.subplots(2,1,figsize=(10,5),layout='constrained',sharex=True)
axes[0].plot(t,e,color='#00796b')
axes[0].set_ylabel('Error (pitches)')
axes[1].plot(t,l,label='Left',color='#264968')
axes[1].plot(t,r,label='Right',color='#cb561f')
axes[1].legend()
axes[1].set(xlabel='Time (s)',ylabel='Signed PWM')
for ax in axes:
    ax.axvline(2.5,color='#89959e',ls='--')
    ax.grid(alpha=.18)
fig.suptitle('LinePilot-MK11   /   Synthetic lateral step at 2.5 s')
fig.savefig('Results/response.png',dpi=160)
