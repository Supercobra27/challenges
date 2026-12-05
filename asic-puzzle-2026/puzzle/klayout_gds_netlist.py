import klayout.db as db

# 1. Load GDS
layout = db.Layout()
layout.read("puzzle.gds")

# 2. Extract Netlist from Layout
l2n = db.LayoutToNetlist()
# KLayout maps interconnected polygons to pins/nets
netlist = l2n.extract_netlist()

# 3. Write out directly as structural Verilog or CDL/SPICE
netlist.write("puzzle_extracted.v", db.NetlistFormatVerilog())
print("Successfully extracted structural Verilog from GDS!")
