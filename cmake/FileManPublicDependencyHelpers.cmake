function(_fm_internal_show_private_module_warning)
  if(FM_NO_PRIVATE_MODULE_WARNING OR FM_FIND_PRIVATE_MODULE)
    return()
  endif()

  get_cmake_property(warning_shown __fm_private_module_warning_shown)
  if(warning_shown)
    return()
  endif()

  message(
    WARNING
      "This project is using headers of the private module and will therefore be tied to this "
      "specific FileMan module build version."
      "Running this project against other versions of FileMan may crash at any arbitrary point. "
      "This is not a bug, but a result of using FileMan internals. You have been warned! "
      "\nYou can disable this warning by setting FM_NO_PRIVATE_MODULE_WARNING to ON.")
  set_property(GLOBAL PROPERTY __fm_private_module_warning_shown TRUE)
endfunction()
