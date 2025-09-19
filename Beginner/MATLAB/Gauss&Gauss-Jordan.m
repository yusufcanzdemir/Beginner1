a=[3,1,-1,2;2,-2,3,15;1,-1,2,9];
[sat,sut]=size(a);

for i=1:sat
    a(i,:)=a(i,:)/a(i,i);
    for j=i+1:sat
        a(j,:) = a(j,:) - a(j,i)*a(i,:);
    end
end
%Gauss Eliminasyonu
for i=1:sat
    for j=i+1:sat
        a(i,:) = a(i,:) - a(i,j)*a(j,:);
    end
end
%Gauss-Jordan Eliminasyonu
disp(a);
