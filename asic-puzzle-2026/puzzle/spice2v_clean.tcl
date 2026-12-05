proc spice2v_clean {spice_in verilog_out module_name} {
    if {![file exists $spice_in]} {
        puts "Error: File $spice_in not found!"
        return
    }

    set in [open $spice_in r]
    set content [read $in]
    close $in

    # 1. Un-wrap SPICE continuation lines (lines starting with +)
    regsub -all {\n\+} $content " " clean_content

    # 2. Define power/ground patterns to strip out (case-insensitive)
    set pwr_patterns {VPWR VGND VDD VSS VPB VNB vdd gnd vccd1 vssd1 vdda1 vssa1}

    set out [open $verilog_out w]
    puts $out "// Functional Structural Verilog (Power/Ground Stripped)"
    puts $out "module $module_name ();\n"

    set count 0
    foreach line [split $clean_content "\n"] {
        set line [string trim $line]

        # Match SPICE subcircuit calls: Xinst_name net1 net2 ... cell_type
        if {[string match -nocase "X*" $line]} {
            set tokens [regexp -inline -all -- {\S+} $line]
            if {[llength $tokens] >= 3} {
                set inst [string range [lindex $tokens 0] 1 end]
                set cell [lindex $tokens end]
                set raw_nets [lrange $tokens 1 end-1]

                set conn {}
                set idx 0
                foreach net $raw_nets {
                    # Check if this net is a power or ground net
                    set is_pwr 0
                    foreach pwr $pwr_patterns {
                        if {[string equal -nocase $net $pwr]} {
                            set is_pwr 1
                            break
                        }
                    }

                    # Only include functional signal nets
                    if {!$is_pwr} {
                        lappend conn ".pin_$idx\($net\)"
                    }
                    incr idx
                }

                puts $out "  $cell $inst ( [join $conn ", "] );"
                incr count
            }
        }
    }

    puts $out "\nendmodule"
    close $out
    puts "Successfully exported $count instances to $verilog_out (power lines removed)!"
}
