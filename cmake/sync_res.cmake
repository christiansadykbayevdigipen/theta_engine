#
# This file was built with the assistance of generative AI.
#

# Makes DEST_DIR an exact mirror of SOURCE_DIR.
# Run by the sync_res target on every build; you never need to run it yourself.
#   cmake -DSOURCE_DIR=<res folder> -DDEST_DIR=<bin/res folder> -P sync_res.cmake
#
# 1. Copies files that are missing from DEST_DIR or newer in SOURCE_DIR.
#    Unchanged files are skipped, which keeps builds fast with large assets.
# 2. Deletes files and folders in DEST_DIR that no longer exist in SOURCE_DIR.

if(NOT DEFINED SOURCE_DIR OR NOT DEFINED DEST_DIR)
    message(FATAL_ERROR "sync_res.cmake has failed. The reason being, SOURCE_DIR and DEST_DIR must both be set.")
endif()

if(NOT IS_DIRECTORY "${SOURCE_DIR}")
    message(FATAL_ERROR "sync_res.cmake has failed. The reason being, the source folder ${SOURCE_DIR} does not exist.")
endif()

# Step 1: copy new and changed files.
file(GLOB_RECURSE source_files RELATIVE "${SOURCE_DIR}" "${SOURCE_DIR}/*")

foreach(relative_path IN LISTS source_files)
    set(source_file "${SOURCE_DIR}/${relative_path}")
    set(dest_file "${DEST_DIR}/${relative_path}")

    # A copied file gets the time of the copy, so it is newer than its source
    # until the source is edited again.
    if(EXISTS "${dest_file}" AND NOT "${source_file}" IS_NEWER_THAN "${dest_file}")
        continue()
    endif()

    get_filename_component(dest_folder "${dest_file}" DIRECTORY)
    file(MAKE_DIRECTORY "${dest_folder}")
    file(COPY_FILE "${source_file}" "${dest_file}")
endforeach()

# Step 2: delete anything that was removed from the source folder.
file(GLOB_RECURSE dest_entries LIST_DIRECTORIES true RELATIVE "${DEST_DIR}" "${DEST_DIR}/*")

foreach(relative_path IN LISTS dest_entries)
    if(EXISTS "${SOURCE_DIR}/${relative_path}")
        continue()
    endif()

    # Removing a folder also removes everything inside it. Later entries from that
    # folder no longer exist, and removing a missing path does nothing.
    file(REMOVE_RECURSE "${DEST_DIR}/${relative_path}")
endforeach()
