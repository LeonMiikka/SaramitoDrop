
#ifndef BASILISK_PLAY_SARAMITO_H
#define BASILISK_PLAY_SARAMITO_H
#endif //BASILISK_PLAY_SARAMITO_H



#include "log-conform.h"



#ifndef MODEL
#define MODEL 1 //MODEL = 0 corredponds to the Bingham model, while MODEL = 1 corresponds to the Herschel-Bulkley model
#endif

#ifndef VOF
#define VOF 1
#endif

#ifndef AXI
# define AXIS 1
#endif





double tau_y;      // Yield stress
double K;          // Consistency index
double fi;         // Flow index
double epsilon;    // Regularization parameter
double lamb_c;     // Characteristic relaxation time
double mupp;       // Characteristic polymeric viscosity
double mus;        // Solvent viscosity (only for monophasic flows)
double rhoc;       // Density (only for monophasic flows)

scalar tau_norm[], deviatoric[], yielded[], mupc[], lamb[];

event defaults (i = 0)
{
  lambda = lamb;   // Relaxation time
  mup = mupc;      // Polymeric viscosity

#if !VOF  // For monophasic flows
  const face vector muss[] = {mus,mus};
  mu = muss;      // Solvent viscosity
  const scalar rhocc[] = rhoc;
  rho = rhocc;    // Density
#endif
}




 /* Calculating $\mu_p$ and $\lambda$ in the event properties */
event properties (i++)
{
#if !VOF
  foreach()
  {
#if !AXIS
    tau_norm[] = sqrt(sq((tau_p.x.x[]-tau_p.y.y[])/2) + sq(tau_p.x.y[]));   //Frobernoius norm of the deviatoric polymeric stress tensor. Obs.: I still have to verify the axisymmetric case.
#else
    tau_norm[] = sqrt(0.5)*sqrt( sq(tau_p.x.y[]) + sq(tau_p.y.x[]) + sq((2*tau_p.x.x[]-tau_p.y.y[]-tau_qq[])/3) + sq((2*tau_p.y.y[]-tau_p.x.x[]-tau_qq[])/3)+ sq((2*tau_qq[]-tau_p.y.y[]-tau_p.x.x[])/3) );
#endif


    if (tau_norm[] <= tau_y + epsilon)   // epsilon is the regularization parameter
    {
     deviatoric[] = tau_y + epsilon;
     yielded[] = 0.;
    }
    else
    {
      deviatoric[] = tau_norm[];
      yielded[] = 1.;
    }
  }
  boundary ({tau_norm, deviatoric, yielded});

  foreach()
  {
#if defined  MODEL
    mupc[] = pow( (K * pow(deviatoric[], fi)/(deviatoric[] - tau_y)), 1/fi);  // Herschel-Bulkley model
#else
    mupc[] = deviatoric[]/(deviatoric[] - tau_y);   // Bingham model
#endif
    lamb[] = lamb_c * mupc[] / mupp;
  }
  boundary ({mupc, lamb});

 foreach()  // distinguishes the yielded and unyielded regions
 {
    if(tau_norm[] > tau_y)
    {
      yielded[] = 1.;
    }
    else
    {
      yielded[] = 0.;
    }
  }
  boundary ({yielded});
#endif



#if VOF    // For two phases flows
  double ff = 0.99;
  foreach()
  {
#if !AXIS
    tau_norm[] = sqrt(sq((tau_p.x.x[]-tau_p.y.y[])/2) + sq(tau_p.x.y[]));   //Frobernoius norm of the deviatoric polymeric stress tensor. Obs.: I still have to verify the axisymmetric case.
#else
    tau_norm[] = sqrt(0.5)*sqrt( sq(tau_p.x.y[]) + sq(tau_p.y.x[]) + sq((2*tau_p.x.x[]-tau_p.y.y[]-tau_qq[])/3) + sq((2*tau_p.y.y[]-tau_p.x.x[]-tau_qq[])/3)+ sq((2*tau_qq[]-tau_p.y.y[]-tau_p.x.x[])/3) );
#endif

    if (tau_norm[] <= tau_y + epsilon && f[] > ff)
    {
#if MODEL
     mupc[] = max(pow( (K * pow(tau_norm[] + epsilon, fi)/(epsilon)), 1/fi), 0.);   // Herschel-Bulkley fluid
#else
      mupc[] = max((tau_y + epsilon)/(epsilon), 0.);  // Bingham fluid
#endif
    }

    else if (f[] < 1. - ff)
      mupc[] = 0.;

    else if (tau_norm[] > tau_y + epsilon && f[] > ff)
    {
#if MODEL
      mupc[] = max(pow( (K * pow(tau_norm[], fi)/(tau_norm[] - tau_y)), 1/fi), 0.);    // Herschel-Bulkley model
#else
      mupc[] = max(tau_norm[]/(tau_norm[] - tau_y), 0.);  // Bingham model
#endif
    }
    else if (f[] > 1. - ff && f[] < ff)
    {
      int c1, c2, c3, c4;
      c1 = c2 = c3 = c4 = 1;
      if (f[-1,0] > 1. - ff && f[-1,0] < ff)
        c1 = 0;
      if (f[1,0] > 1. - ff && f[1,0] < ff)
        c2 = 0;
      if (f[0,-1] > 1. - ff && f[0,-1] < ff)
        c3 = 0;
      if (f[0,1] > 1. - ff && f[0,1] < ff)
        c4 = 0;

      if (c1 == 0 && c2 == 0 && c3 == 0 && c4 ==0)
      {
        //      printf("%d %d %d %d %g\n", c1, c2, c3, c4, f[]);
        mupc [] = 0.;
      }
      else
        mupc[] = max((mupc[-1,0]*c1 + mupc[1,0]*c2 + mupc[0,-1]*c3 + mupc[0,1]*c4) * f[] / (c1 + c2 + c3 + c4), 0.);
    }

    lamb[] = max(lamb_c*mupc[]/mupp, 0.);
  }
  boundary ({tau_norm, mupc, lamb});


  foreach()
  {
    if(tau_norm[] > tau_y*f[] || f[] < ff)
    {
      yielded[] = 1.;
    }
    else
    {
      yielded[] = 0.;
    }
  }
  boundary ({yielded});
#endif
}