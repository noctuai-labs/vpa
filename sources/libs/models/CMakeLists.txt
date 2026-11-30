MACRO(NCT_ADD_ENCRYPTED_MODEL target plaintext encrypted)
    IF (ENCRYPT_MODELS)
        INSTALL(CODE
                "execute_process(
                COMMAND nct_sec_internal encrypt /opt/noctuai/secret ${plaintext} ${encrypted}
                WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                COMMAND_ERROR_IS_FATAL ANY)
            ")
    ENDIF ()
ENDMACRO()


ADD_SUBDIRECTORY(nct-fall-classifiers)
ADD_SUBDIRECTORY(nct-detectors)
ADD_SUBDIRECTORY(nct-firesmoke-classifiers)
ADD_SUBDIRECTORY(nct-ppe-classifiers)

if (BUILD_NCBIR)
    ADD_SUBDIRECTORY(nct-pose-estimators)
    ADD_SUBDIRECTORY(nct-appearance-anomaly-classifier)
    ADD_SUBDIRECTORY(nct-motion-anomaly-classifier)
    ADD_SUBDIRECTORY(nct-action-classifiers)
endif ()