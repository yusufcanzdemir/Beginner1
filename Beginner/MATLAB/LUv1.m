A=[3 -2 4 1;2 2 5 1; 4 3 6 1;1 -4 3 2]; 
C=[-4;3;2;-1]; 

[r,c]=size(A); %r: denklem sayisi, c: bilinmeyen sayisi 
n=r; %kare matris oldugu icin r=c -> nxn 
U=A; 
L=eye(size(A)); 
for k=1:n-1   
for j=k+1:n 
L(j,k)=U(j,k)/U(k,k); 
U(j,:)= U(j,:) - U(k,:)/U(k,k)*U(j,k); 
end 
end 
%LZ=C 
Z=zeros(size(C)); 
Z(1)=C(1)/L(1,1); 
for i=2:n 
Z(i)= C(i)-L(i,1:i-1)*Z(1:i-1); 
end 
%UX=Z 
X=zeros(size(Z)); 
X(n)=Z(n)/U(n,n); 
for i=n-1:-1:1 
X(i)= (Z(i)-U(i,i+1:n)*X(i+1:n))/U(i,i)
end
