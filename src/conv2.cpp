#include "srcnn.h"
#include <algorithm>
// implements conv2 layer of SRCNN
void conv2(ftmap_t input_ftmap[N1][H][W],
           param_t conv2_weights[N2][N1][F2][F2],
           param_t conv2_biases[N2],
           ftmap_t output_ftmap[N2][H][W])
{
    // implement conv2 layer of SRCNN here
	param_t temp_sum=0;
	const int padding=(F2/2);

	int inh;
	int inw;
	int tem_inh;
	int tem_inw;
	Out_lopp:
	for(int i=0;i<N2;i++ ){

		Out_loop1:
		for(int j=0;j<H;j++){

			out_loop2:
			for(int k=0;k<W;k++){
				temp_sum=0;

				in_loop2:
				for(int l=0;l<N1;l++ ){


					for(int ke=0;ke<F2;ke++ ){

						for(int ken=0;ken<F2;ken++ ){
							inh=j+ke;
							inw=k+ken;
							tem_inh=std::max(std::min(inh-padding,H-1) ,0);
							tem_inw=std::max(std::min(inw-padding,W-1) ,0);
							temp_sum+=conv2_weights[i][l][ke][ken]*input_ftmap[l][tem_inh][tem_inw];
						}

					}

				}
				temp_sum+=conv2_biases[i];
				output_ftmap[i][j][k]=temp_sum >0 ? temp_sum :0;
			}

		}


	}
}
