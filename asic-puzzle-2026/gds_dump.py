import gdsfactory as gf

# Import your existing GDS file
c = gf.import_gds("puzzle.gds")

# Get the underlying klayout.db.Cell object directly
klayout_cell = c.kdb_cell 

# Now write out the text file
layout = klayout_cell.layout()

with open("output_readable.txt", "w") as f:
    f.write(f"Cell Name: {klayout_cell.name}\n")
    f.write(f"Layout DBU: {layout.dbu} um\n")
    f.write("=" * 40 + "\n\n")

    for layer_idx in layout.layer_indices():
        info = layout.get_info(layer_idx)
        shapes = klayout_cell.shapes(layer_idx)
        if not shapes.is_empty():
            f.write(f"Layer {info.layer}/{info.datatype}:\n")
            for shape in shapes.each():
                f.write(f"  - {shape}\n")

print("Successfully generated output_readable.txt")
