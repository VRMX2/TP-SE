conf t
ipv6 unicast-routing

interface g0/0
ipv6 address 2001:db8:1::1/64
no shutdown

ipv6 address fe80::1 link-local

show ipv6 interface brief

show ipv6 route

show ipv6 neighbors



int nom interface ninterface
ipv6 enable
ipv6 address @ipv6/masque 
no shutdown
exit

ipv6 unicast-routing

ipv6 router ip resea/mask

netsh interface ipv6 show neighbors
show ipv6 neighbors

