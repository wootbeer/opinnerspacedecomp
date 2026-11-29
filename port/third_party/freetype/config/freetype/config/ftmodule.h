/* The modules of the port's FreeType build: TrueType fonts (sfnt and the
 * truetype driver with its bytecode interpreter) and the monochrome
 * rasteriser. */
FT_USE_MODULE( FT_Driver_ClassRec, tt_driver_class )
FT_USE_MODULE( FT_Module_Class, sfnt_module_class )
FT_USE_MODULE( FT_Renderer_Class, ft_raster1_renderer_class )
