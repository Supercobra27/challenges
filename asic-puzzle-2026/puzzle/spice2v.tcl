proc spice2v {spice_in verilog_out module_name} {
    if {![file exists $spice_in]} {
        puts "Error: File $spice_in not found!"
        return
    }
    
    set in [open $spice_in r]
    set content [read $in]
    close $in

    # Un-wrap SPICE continuation lines (lines starting with +)
    regsub -all {\n\+} $content " " clean_content

    set out [open $verilog_out w]
    puts $out "module $module_name ();\n"

    set count 0
    foreach line [split $clean_content "\n"] {
        set line [string trim $line]
        if {[string match -nocase "X*" $line]} {
            set tokens [regexp -inline -all -- {\S+} $line]
            if {[llength $tokens] >= 3} {
                set inst [string range [lindex $tokens 0] 1 end]
                set cell [lindex $tokens end]
                set nets [lrange $tokens 1 end-1]

                set conn {}
                set idx 0
                foreach net $nets {
                    lappend conn ".pin_$idx\($net\)"
                    incr idx
                }
                puts $out "  $cell $inst ( [join $conn ", "] );"
                incr count
            }
        }
    }

    puts $out "\nendmodule"
    close $out
    puts "Successfully extracted $count standard cell instances to $verilog_out!"
}
