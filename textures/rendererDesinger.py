import csv
import math

data = """uniqueId,x,y,z,mass,radius,star_temp,isSolid,parent,isStar
5853498713190525696P0,-0.8428570168718496,0.2270481515170014,0.9660034123175791,1.4297308679438667,1.5746352447135334,0.0,True,5853498713190525696,False
5853498713190525696P1,-0.8428639453887034,0.2270481515170014,0.9660070001553049,0.8245396557720706,0.8745104234292049,0.0,True,5853498713190525696,False
5853498713190525696P2,-0.8428666666879808,0.2270481515170014,0.9660007731039967,1.8791567457374014,2.0250939664426593,0.0,True,5853498713190525696,False
5853498713190525696P3,-0.8428733720131318,0.2270481515170014,0.9659995813073452,1.0883017912140898,1.025271011008308,0.0,True,5853498713190525696,False
5853498713190525696P4,-0.8428823056052102,0.2270481515170014,0.9660073616191407,1.7606341567782546,1.8837999946130135,0.0,True,5853498713190525696,False
5853498713190525696,-0.8428588652413734,0.2270481515170014,0.9660048313610846,0.4896770854967117,0.16237111,2829.3542,,,True
"""

# parse CSV
rows = list(csv.DictReader(data.strip().splitlines()))

# split into P objects and last object
p_objects = []
last_object = None

for r in rows:
    if "P" in r["uniqueId"]:
        p_objects.append(r)
    else:
        last_object = r

# convert last object position
lx = float(last_object["x"])
ly = float(last_object["y"])
lz = float(last_object["z"])

print("Distances to last object:\n")

for obj in p_objects:
    x = float(obj["x"])
    y = float(obj["y"])
    z = float(obj["z"])

    dx = lx - x
    dy = ly - y
    dz = lz - z

    dist = math.sqrt(dx*dx + dy*dy + dz*dz)

    print(f"{obj['uniqueId']}:")
    print(f"  dx = {dx}")
    print(f"  dy = {dy}")
    print(f"  dz = {dz}")
    print(f"  total distance = {dist}\n")