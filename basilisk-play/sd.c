//#include "grid/multigrid.h"
//#include "navier-stokes/centered.h"
//#include "log-conform.h"
//#include "two-phase.h"
//#include "tension.h"
//#include "saramito.h"

//#include "view.h"



/*
#define DT_MAX 1e-3 // Maximum time step
#define Re 1. // Reynolds number
#define Pl 0.2 // Plastic number
#define U 1. // Characteristic velocity
#define HEIGHT 1. // The domain size
#define gamma_c U/HEIGHT // Characteristic strain rate
#define density 1. // Density
#define nnn 0.7 // Power index
#define BETA 0.5 // Ratio of the solvent viscosity to the total viscosity
#define MU0 8*density*U*U/(Re*gamma_c) // Total viscoelastic viscosity
#define MUP ((1. - BETA)*MU0) // Polymer viscosity
#define MUS (BETA*MU0) // Solvent viscosity
#define WI 1.0 // Weissberger number
#define uwall(t) (1.) // The wall velocity
*/







//scalar yielded[];
//scalar mupc[];
//scalar fnorm[];
//scalar srp[];
//scalar lamb[];
//scalar deviatoric[];

//double tau_y, K, epsilon;
//double Nreg = 1e2;
//double tEnd = 10.;

//int DEVIATORIC = 1;



int main()
{

  printf("Starting....");

  //periodic (right);
  //DT = DT_MAX;
  //init_grid (1 << 8);
  //size(HEIGHT);

  //lambda = lamb;
  //mup = mupc;

  //const face vector mus[] = {MUS,MUS};
  //mu = mus;
  //const scalar rhoc[] = density;
  //rho = rhoc;

  //tau_y = Pl*8*density*U*U*(1-BETA)/Re;
  //K = (MUP*gamma_c - tau_y)/pow(gamma_c,nnn);
  //epsilon = tau_y/(Nreg * MUP * gamma_c);

  //stokes = true ;

  run();
}

//u.t[top]    = dirichlet(uwall(t));
//u.t[bottom] = dirichlet(0.);



event init (i = 0)
{
  //foreach()
  //  u.x[] = y;
  //boundary ((scalar *){u});
}


event logfile(i += 1) {
  printf("FUCKING WORK FFS");
}



/*
event logfile(i+=1)
{
  int j = 0;
  scalar le[];
  foreach()
  {
    le[] = level;
    j++;
  }
  stats s = statsf(le);
  printf ("i = %d t = %g, #cells = %d, le.min = %g, le.max = %g DEV = %d WI = %.3f tau_y = %.3f K = %.3f n = %.3f BETA = %.3f\n", i,t,j, s.min, s.max, DEVIATORIC, WI, tau_y, K, nnn, BETA);
  fflush(stdout);
}
*/



/*
event properties (i=0; i++)
{
  foreach()
  {
   //mupc[] = MUP;   // this line reduces the code to the Oldroyd-B model
    if (DEVIATORIC == 1)
      fnorm[] = sqrt(0.5)*sqrt(sq((tau_p.x.x[]-tau_p.y.y[])/2) + sq(tau_p.x.y[]) + sq(tau_p.y.x[]) + sq((tau_p.y.y[]-tau_p.x.x[])/2));   //Frobernoius norm of the deviatoric polymeric stress tensor
    if (DEVIATORIC == 0)
      fnorm[] = tau_p.x.y[]; //Frobernoius norm of the polymeric stress tensor shear components

    // strain rate on the plastic component of the mechanical analog
    if (fnorm[] - tau_y <= 0)
      srp[] = 0.;
    else
      srp[] = pow((fnorm[] - tau_y)/K, 1/nnn);

    if (fnorm[] - tau_y <= 0)
     deviatoric[] = tau_y + epsilon;
    else
      deviatoric[] = fnorm[];
  }
  boundary ({fnorm});
  boundary ({srp});
  boundary ({deviatoric});

  foreach()
  {
    mupc[] = pow( (K * pow(deviatoric[], nnn)/(deviatoric[] - tau_y)), 1/nnn);
  }
  boundary ({mupc});

  foreach()
  {
     lamb[] = 1. * mupc[] / MUP;
  }
  boundary ({lamb});

//
  foreach()
  {
      if (srp[]*mupc[]/(gamma_c*MUP) > Pl)
      {
        yielded[] = 1.;
      }
      else
      {
        yielded[] = 0.;
      }
  }
  boundary ({yielded});//

}
*/

event end (i = 1.) {
  printf("done, ffs");
  //DEVIATORIC = 0;
}