#include "cub3d.h"

/**
 * @note simplified function call. remove main here before merging.
 */
int main(int argc, char *argv[])
{
	handle_arguments(argc, argv);

	return (0);
}

/**
 * @todo No player found on map @note Completed by accident?
 * @todo Too many players on map @note completed
 * @todo Map is empty
 * @todo Invalid map character, not 0 1 ' ' or NESW.
 * @todo Missing NO SO EA WE F C
 * @todo Duplicate NO SO EA WE F C
 * @todo Texture file doesnt exist.
 * @todo File is empty.
 * @todo Map is not enclosed
 * @todo Make sure texture is not added after the map. 
 * @todo Map is too early in file
 * @todo tabs + spaces in maps
 * @todo multiple blank lines in between map texture
 * @todo Map has no walkable tiles, and only spaces.
 * @todo Line says NO with nothing after, etc...
 */

//  if map line 1 is not all 1s and last line is not all 1s. 
//  also if 1.0 does not equal 1 and if end length -1 not 1 then map not closed.
//  would still need to check for tabs and spaces i guess here.

//  if map grid isnt 1, 0 or space. nuke it.
//  if lines in beginning are NOT NO SO EA WE F C, then there is a problem
//  if SO count etc > 1 nuke it.
//  as we go through the lines. if there are spaces in middle somwhere, nuke it. 
//  unless pos -1 and pos +1 is wall. IF SO, save them
//  because we need to store temp grids to make sure that the top and bottom line from that pos is enclosed.
