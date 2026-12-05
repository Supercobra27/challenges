import sys
from pathlib import Path
import klayout.db as db
import klayout.lay as lay


def render_gds_to_png(
    gds_path: str,
    output_png: str = "output.png",
    width: int = 1920,
    height: int = 1080
):
    gds_file = Path(gds_path)
    if not gds_file.exists():
        raise FileNotFoundError(f"GDS file not found: {gds_path}")

    # 1. Load the GDS database directly
    layout = db.Layout()
    print(f"Reading GDS file: {gds_file}")
    layout.read(str(gds_file))

    top_cell = layout.top_cell()
    if top_cell is None:
        raise RuntimeError(f"No top cell found in {gds_file}.")

    print(f"Top Cell Name: {top_cell.name}")
    print(f"Database Unit (DBU): {layout.dbu} um")

    # 2. Setup Offscreen Viewport
    view = lay.LayoutView()
    
    # Hide top cell frame/text overlay and show actual layout content
    view.show_layout(layout, False)
    view.active_cellview().cell_index = top_cell.cell_index()

    # 3. Automatically add layer color/style definitions for all present layers
    view.add_missing_layers()

    # 4. Fit view to entire top cell bounding box
    view.zoom_fit()

    # 5. Export high-resolution PNG image
    view.save_image(output_png, width, height)
    print(f"Successfully saved layout render to: {output_png}")


if __name__ == "__main__":
    # Accepts GDS path as first argument or defaults to adder_demo.gds
    input_gds = sys.argv[1] if len(sys.argv) > 1 else "adder_demo.gds"
    output_image = sys.argv[2] if len(sys.argv) > 2 else "adder_demo.png"

    render_gds_to_png(input_gds, output_image)
