a=[3,1,-1;2,-2,3;1,-1,2];
sonuc=[2;15;9];
[satir sutun] = size(a);
detA = det(a);

for i=1:satir
    b = a;
    b(:,i)=sonuc;
    detc = det(b);
    disp(detc/detA);
end
