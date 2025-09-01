

function result=calculateC(data,R)
% data=[850,740]
%Sample Data
I_w1=data(:,5);
I_w2=data(:,1);
ppf=5; dpf=6; L=R;


dOD_w1 = -log(I_w1/mean(I_w1));
dOD_w2 = -log(I_w2/mean(I_w2));

E = GetExtinctions([850 740]);          %E = [e at 830-HbO e at 830-HbR e at 830-Lipide at 830-H2O e at 830-AA;
                                           %     e at 690-HbO e at 690-HbR e at 690-Lipide at 690-H2O e at 690-AA];

E=E(1:2,1:2);                              %Only keep HbO/HbR parts

dOD_w1_L = dOD_w1 * ppf/(dpf*L);         %Pre-divide by pathlength (dpf,pvc etc)
dOD_w2_L = dOD_w2 * ppf/(dpf*L);

dOD_L = [dOD_w1_L dOD_w2_L];             %Concatinate the 2(or more)wavelengths

                                         %I put pathlength into dOD_L so that I can preform one matrix inversion


Einv = inv(E'*E)*E';                     %Linear inversion operator (for 2 or morewavelengths)

HbO_HbR = Einv * dOD_L';
                                          %Solve for HbO and HbR (This is the least-squares solution for unlimited #of wavelengths)

HbO = HbO_HbR(1,:);
HbR = HbO_HbR(2,:);
result={HbR,HbO};