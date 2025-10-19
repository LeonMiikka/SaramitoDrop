#include "navier-stokes/centered.h"
#include "two-phase.h"
#include "log-conform.h"
#include "tension.h"
#include "view.h"
#include "utils.h"



// SIMULATION DEFINES
#define MAX_LVL 6
#define MIN_LVL 4

#define T_END 5.



// GLOBAL DEFINES

#define U 1.0                   // Upper wall velocity [m/s]

#define Re 0.5                  // Reynolds number
#define We 0.5                  // Webers number
#define Pl 0.5                  // Plastic number

#define Nreg 1.e1
#define nnn .8

#define ff .99



// MATRIX VARS
double L = 16.;

double rho_m = 1.0;             // Matrix density
double mu_s_m = 0.1;            // Matrix solvent viscosity
double mu_p_m = 0.9;            // Matrix polymer viscosity
double beta_m = 0.5;            // Matrix solvent fraction

double deb_m = 1.;



// DROPLET VARS
double D = 2.;

double rho_d = 1.0;             // Droplet density
double mu_s_d = 0.1;            // Droplet solvent viscosity
double mu_p_d = 0.9;            // Droplet polymer viscosity
double beta_d = 0.5;            // Droplet solvent fraction

double deb_d = 1.;

double tau_y_d, gamma_c, epsilon;
//double K;



// GLOBAL VARS



// SIMULATION VARS
scalar mu_p[], lam[], tau_norm[], yielded[];

u.t[top]    = dirichlet (t <= 3. ? y : 0);
u.t[bottom] = dirichlet (t <= 3. ? y : 0);


int main() {

    DT = 1e-3;

    // Geometry
    L0 = L;
    origin(-L0/2., -L0/4.);
    periodic(right);
    
    // Physical
    rho1 = rho_m;
    rho2 = rho_d;
    mu1 = mu_s_m;
    mu2 = mu_s_d;

    gamma_c = U / D;
    tau_y_d = Pl * mu_p_d * gamma_c;
    epsilon = tau_y_d / (Nreg * (mu_s_d + mu_p_d));
    //K = (mu_p_d - tau_y_d / gamma_c) / pow(gamma_c, nnn - 1)

    f.sigma = 1. / We;

    lambda = lam;
    mup = mu_p;

    // Simulation
    init_grid(1 << 6);
    run();
}



event init (i = 0) {

    //mask (y > 4 ? top : none);

    fraction(f, 1. - (sq(x) + sq(y)));

	foreach() {
        u.x[] = y;
	}

    boundary((scalar *){u});
}



event properties (i++)
{
    foreach()
    {
        tau_norm[] = sqrt(sq((tau_p.x.x[] - tau_p.y.y[]) / 2) + sq(tau_p.x.y[]));  // Norm of the deviatoric part of the polymeric stress tensor
        
        if (f[] > ff) {
            if (tau_norm[] <= tau_y_d + epsilon) {
                // Fully inside droplet, unyielded
                mu_p[] = max((tau_y_d + epsilon) / epsilon, 0.);  // Bingham fluid
                //mupd[] = pow( (K * pow(tau_norm[] + epsilon, nnn)/(epsilon)), 1/nnn);   // Herschel-Bulkley fluid
            }
            else {
                // Fully inside droplet, yielded
                mu_p[] = mu_p_d;
            }
            lam[] = max(deb_d * mu_p[] / mu_p_d, 0.);
        }
        else if (f[] < 1. - ff) {
            // Fully outside droplet
            mu_p[] = mu_p_m;
            lam[] = max(deb_m * mu_p[] / mu_p_m, 0.);
        }
        else {
            // Interface region
            mu_p[] = f[] * ((tau_norm[] <= tau_y_d + epsilon) ? max((tau_y_d + epsilon) / epsilon, 0.) : mu_p_d) + (1. - f[]) * mu_p_m;
            lam[] = f[] * max(deb_d * mu_p[] / mu_p_d, 0.) + (1. - f[]) * max(deb_m * mu_p[] / mu_p_m, 0.);
        }

        // Identifying the yield and unyield regions
        if (tau_norm[] > tau_y_d * f[] || f[] < ff) {
            yielded[] = 1.;
        }
        else {
            yielded[] = 0.;
        }
    }
    boundary ({tau_norm, mu_p, lam, yielded});
}



event movies (i += 10)
{
    clear(); 
    view(fov = 6., tx = 0.0, ty = 0.0);
    
    scalar vel[];
    foreach()
        vel[] = pow(sq(u.x[])+sq(u.y[]), 0.5);
    boundary({vel});
    draw_vof ("f");
    squares("vel", linear = true);
    save("movie_vel.mp4");

    /*
    draw_vof ("f");
    squares("mupd", linear = true);
    save("movie_mu.mp4");

    scalar tau_pp[];
    foreach()
    {
        tau_pp[] = pow(0.5*(sq(tau_p.x.x[])+sq(tau_p.y.y[])+sq(tau_p.x.y[])+sq(tau_p.y.x[])),0.5);
    }
    boundary({tau_pp});
    draw_vof ("f");
    squares("tau_pp", linear = true);
    save("movie_tau_p.mp4");

    draw_vof ("f");
    squares("yielded");
    save("movie_yield.mp4");
    */
}



event log_tick (i += 10) {
	printf("t = %g\n", t);
}



event end (t = T_END) {
    //printf("Finished with t = %g\n", t);
}