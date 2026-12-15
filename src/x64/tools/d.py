import sys; sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64\lifter')
import uidis as U
for a in sys.argv[1:]: print('====',a,U.NAMES.get(int(a,16))); print('\n'.join(U.listing(int(a,16))))
