#
# Included by the "sources" files of the Windows 2000 builds (viostor\w2k,
# NetKVM\NDIS5), which build with either the Windows Server 2003 DDK or
# WDK 6001. Defines DDK2003 when building with the 2003 DDK, so that they
# use the stand-ins for what its headers lack only there: the WDK has
# them, and a stand-in would clash with or hide its own.
#
# The WDK has an inc\api folder (warning.h is force-included from it);
# the 2003 DDK does not.
#
!IF !EXIST($(BASEDIR)\inc\api\warning.h)
DDK2003=1
!ENDIF
